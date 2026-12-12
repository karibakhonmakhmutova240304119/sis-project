#include "database.hpp"
#include "student.hpp"
#include "validation.hpp"

#include <cstdlib>
#include <iostream>
#include <map>
#include <set>
#include <string>

namespace {

const char* const USAGE =
    "Usage: sis <command> [options]\n"
    "Commands:\n"
    "  add    --id N --name X --surname X --dept X --email X\n"
    "  list\n"
    "  update --id N [--name X] [--surname X] [--dept X] [--email X]\n"
    "  delete --id N\n";

// Reads "--key value" pairs starting at argv[2]. Returns false and sets `error` on bad input.
bool parseArgs(int argc, char* argv[], std::map<std::string, std::string>& args, std::string& error) {
    static const std::set<std::string> allowed = {"id", "name", "surname", "dept", "email"};
    for (int i = 2; i < argc; i++) {
        const std::string arg = argv[i];
        if (arg.rfind("--", 0) != 0 || !allowed.count(arg.substr(2))) {
            error = "Unknown option: " + arg;
            return false;
        }
        if (i + 1 >= argc) {
            error = "Missing value for " + arg;
            return false;
        }
        args[arg.substr(2)] = argv[++i];
    }
    return true;
}

std::string envOr(const char* name, const char* fallback) {
    const char* value = std::getenv(name);
    return value ? value : fallback;
}

std::string buildConnectionString() {
    return "host=" + envOr("DB_HOST", "localhost") +
           " user=" + envOr("POSTGRES_USER", "sis_user") +
           " password=" + envOr("POSTGRES_PASSWORD", "change_me") +
           " dbname=" + envOr("POSTGRES_DB", "sis_db");
}

bool fail(const std::string& message) {
    std::cerr << "Error: " << message << "\n";
    return false;
}

bool requireId(const std::map<std::string, std::string>& args, int& id) {
    if (!args.count("id")) {
        return fail("--id is required");
    }
    if (!validation::parseId(args.at("id"), id)) {
        return fail("--id must be a positive whole number");
    }
    return true;
}

// Checks the fields that are present. Empty values are rejected.
bool validateFields(const std::map<std::string, std::string>& args) {
    if (args.count("name") && !validation::isValidText(args.at("name"), 100)) {
        return fail("name must be 1-100 characters");
    }
    if (args.count("surname") && !validation::isValidText(args.at("surname"), 100)) {
        return fail("surname must be 1-100 characters");
    }
    if (args.count("dept") && !validation::isValidText(args.at("dept"), 50)) {
        return fail("dept must be 1-50 characters");
    }
    if (args.count("email") && !validation::isValidEmail(args.at("email"))) {
        return fail("Invalid email format");
    }
    return true;
}

std::string getOr(const std::map<std::string, std::string>& args, const std::string& key) {
    const auto it = args.find(key);
    return it == args.end() ? std::string() : it->second;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << USAGE;
        return 1;
    }

    const std::string command = argv[1];
    if (command != "add" && command != "list" && command != "update" && command != "delete") {
        std::cerr << "Unknown command: " << command << "\n" << USAGE;
        return 1;
    }

    std::map<std::string, std::string> args;
    std::string parseError;
    if (!parseArgs(argc, argv, args, parseError)) {
        std::cerr << "Error: " << parseError << "\n" << USAGE;
        return 1;
    }

    // Validate everything BEFORE touching the database.
    Student s;
    if (command == "add") {
        for (const char* key : {"id", "name", "surname", "dept", "email"}) {
            if (!args.count(key)) {
                std::cerr << "Error: All fields required (--id --name --surname --dept --email)\n";
                return 1;
            }
        }
        if (!requireId(args, s.id) || !validateFields(args)) {
            return 1;
        }
    } else if (command == "update") {
        if (!requireId(args, s.id) || !validateFields(args)) {
            return 1;
        }
        if (args.size() < 2) {
            std::cerr << "Error: give at least one field to update\n";
            return 1;
        }
    } else if (command == "delete") {
        if (!requireId(args, s.id)) {
            return 1;
        }
    }
    s.name = getOr(args, "name");
    s.surname = getOr(args, "surname");
    s.dept = getOr(args, "dept");
    s.email = getOr(args, "email");

    try {
        Database db(buildConnectionString());

        if (command == "add") {
            db.addStudent(s);
            std::cout << "Student added successfully.\n";
        } else if (command == "list") {
            const auto students = db.getStudents();
            if (students.empty()) {
                std::cout << "No students found.\n";
                return 0;
            }
            std::cout << "ID | Name | Surname | Dept | Email\n";
            std::cout << "----------------------------------------\n";
            for (const auto& st : students) {
                std::cout << st.id << " | " << st.name << " | " << st.surname
                          << " | " << st.dept << " | " << st.email << "\n";
            }
        } else if (command == "update") {
            db.updateStudent(s);
            std::cout << "Student updated.\n";
        } else {
            db.deleteStudent(s.id);
            std::cout << "Student deleted.\n";
        }
    } catch (const pqxx::unique_violation&) {
        std::cerr << "Error: a student with this ID or email already exists\n";
        return 1;
    } catch (const pqxx::broken_connection&) {
        std::cerr << "Error: cannot connect to the database (is it running? try ./scripts/status.sh)\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
