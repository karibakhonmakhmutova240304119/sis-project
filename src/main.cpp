#include "database.hpp"
#include "student.hpp"
#include <iostream>
#include <string>
#include <regex>
#include <map>
#include <cstdlib>

static bool isValidEmail(const std::string& email) {
    const std::regex pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    return std::regex_match(email, pattern);
}

static std::map<std::string, std::string> parseArgs(int argc, char* argv[]) {
    std::map<std::string, std::string> args;
    for (int i = 2; i < argc; i++) {
        std::string arg = argv[i];
        if (arg.rfind("--", 0) == 0 && i + 1 < argc) {
            args[arg.substr(2)] = argv[++i];
        }
    }
    return args;
}

static std::string buildConnectionString() {
    const char* host = std::getenv("DB_HOST");
    const char* user = std::getenv("POSTGRES_USER");
    const char* password = std::getenv("POSTGRES_PASSWORD");
    const char* database = std::getenv("POSTGRES_DB");

    return "host=" + std::string(host ? host : "localhost") +
           " user=" + std::string(user ? user : "sis_user") +
           " password=" + std::string(password ? password : "change_me") +
           " dbname=" + std::string(database ? database : "sis_db");
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: ./sis <command> [options]\n";
        std::cerr << "Commands: add, list, update, delete\n";
        return 1;
    }

    std::string command = argv[1];
    auto args = parseArgs(argc, argv);

    try {
        std::string connStr = buildConnectionString();
        Database db(connStr);

        if (command == "add") {
            if (!args.count("id") || !args.count("name") ||
                !args.count("surname") || !args.count("dept") ||
                !args.count("email")) {
                std::cerr << "Error: All fields required (--id --name --surname --dept --email)\n";
                return 1;
            }
            Student s;
            s.id = std::stoi(args["id"]);
            s.name = args["name"];
            s.surname = args["surname"];
            s.dept = args["dept"];
            s.email = args["email"];

            if (!isValidEmail(s.email)) {
                std::cerr << "Error: Invalid email format\n";
                return 1;
            }
            db.addStudent(s);
            std::cout << "Student added successfully.\n";
        }
        else if (command == "list") {
            auto students = db.getStudents();
            if (students.empty()) {
                std::cout << "No students found.\n";
                return 0;
            }
            std::cout << "ID | Name | Surname | Dept | Email\n";
            std::cout << "----------------------------------------\n";
            for (const auto& s : students) {
                std::cout << s.id << " | " << s.name << " | " << s.surname
                          << " | " << s.dept << " | " << s.email << "\n";
            }
        }
        else if (command == "update") {
            if (!args.count("id")) {
                std::cerr << "Error: --id is required\n";
                return 1;
            }
            Student s;
            s.id = std::stoi(args["id"]);
            s.name = args.count("name") ? args["name"] : "";
            s.surname = args.count("surname") ? args["surname"] : "";
            s.dept = args.count("dept") ? args["dept"] : "";
            s.email = args.count("email") ? args["email"] : "";

            if (!s.email.empty() && !isValidEmail(s.email)) {
                std::cerr << "Error: Invalid email format\n";
                return 1;
            }
            db.updateStudent(s);
            std::cout << "Student updated.\n";
        }
        else if (command == "delete") {
            if (!args.count("id")) {
                std::cerr << "Error: --id is required\n";
                return 1;
            }
            int id = std::stoi(args["id"]);
            db.deleteStudent(id);
            std::cout << "Student deleted.\n";
        }
        else {
            std::cerr << "Unknown command: " << command << "\n";
            return 1;
        }
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}