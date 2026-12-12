// Integration tests: they talk to a real PostgreSQL database.
// Connection settings come from DB_HOST / POSTGRES_USER / POSTGRES_PASSWORD / POSTGRES_DB.
// If DB_HOST is not set, the tests are skipped (exit code 77 = "skipped" for CTest).
#include "database.hpp"
#include "student.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

static int failures = 0;

#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            std::cerr << "  FAILED: " #condition " (line " << __LINE__ << ")\n"; \
            failures++;                                                         \
        }                                                                       \
    } while (0)

template <typename Exception, typename Function>
static bool throws(Function f) {
    try {
        f();
    } catch (const Exception&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

static const char* env(const char* name, const char* fallback) {
    const char* v = std::getenv(name);
    return v ? v : fallback;
}

static Student make(int id, const std::string& email) {
    Student s;
    s.id = id;
    s.name = "Test";
    s.surname = "User";
    s.dept = "CSE";
    s.email = email;
    return s;
}

static bool exists(Database& db, int id, Student* out = nullptr) {
    for (const auto& s : db.getStudents()) {
        if (s.id == id) {
            if (out) *out = s;
            return true;
        }
    }
    return false;
}

static void cleanup(Database& db) {
    for (int id : {900001, 900002}) {
        try { db.deleteStudent(id); } catch (...) {}
    }
}

static void run(const char* name, Database& db, void (*test)(Database&)) {
    const int before = failures;
    cleanup(db);
    test(db);
    cleanup(db);
    std::cout << (failures == before ? "[PASS] " : "[FAIL] ") << name << "\n";
}

static void test_add_and_list(Database& db) {
    db.addStudent(make(900001, "it1@school.edu"));
    Student s;
    CHECK(exists(db, 900001, &s));
    CHECK(s.name == "Test" && s.email == "it1@school.edu");
}

static void test_duplicate_id_rolls_back(Database& db) {
    db.addStudent(make(900001, "it1@school.edu"));
    CHECK(throws<pqxx::unique_violation>([&] { db.addStudent(make(900001, "other@school.edu")); }));
    Student s;
    CHECK(exists(db, 900001, &s));
    CHECK(s.email == "it1@school.edu");  // the failed insert changed nothing
}

static void test_duplicate_email_rejected(Database& db) {
    db.addStudent(make(900001, "it1@school.edu"));
    CHECK(throws<pqxx::unique_violation>([&] { db.addStudent(make(900002, "it1@school.edu")); }));
    CHECK(!exists(db, 900002));
}

static void test_update_only_given_fields(Database& db) {
    db.addStudent(make(900001, "it1@school.edu"));
    Student change;
    change.id = 900001;
    change.email = "new@school.edu";  // other fields empty = keep
    db.updateStudent(change);
    Student s;
    CHECK(exists(db, 900001, &s));
    CHECK(s.email == "new@school.edu");
    CHECK(s.name == "Test" && s.surname == "User" && s.dept == "CSE");
}

static void test_update_missing_student(Database& db) {
    Student change;
    change.id = 900001;
    change.name = "Nobody";
    CHECK(throws<std::runtime_error>([&] { db.updateStudent(change); }));
}

static void test_delete(Database& db) {
    db.addStudent(make(900001, "it1@school.edu"));
    db.deleteStudent(900001);
    CHECK(!exists(db, 900001));
}

static void test_delete_missing_student(Database& db) {
    CHECK(throws<std::runtime_error>([&] { db.deleteStudent(900002); }));
}

int main() {
    if (!std::getenv("DB_HOST")) {
        std::cout << "DB_HOST is not set - integration tests skipped\n";
        return 77;
    }
    const std::string conn = std::string("host=") + env("DB_HOST", "localhost") +
                             " user=" + env("POSTGRES_USER", "sis_user") +
                             " password=" + env("POSTGRES_PASSWORD", "change_me") +
                             " dbname=" + env("POSTGRES_DB", "sis_db");
    try {
        Database db(conn);
        std::cout << "Running integration tests...\n";
        run("add + list", db, test_add_and_list);
        run("duplicate id: error and rollback", db, test_duplicate_id_rolls_back);
        run("duplicate email rejected", db, test_duplicate_email_rejected);
        run("update changes only given fields", db, test_update_only_given_fields);
        run("update of missing student fails", db, test_update_missing_student);
        run("delete", db, test_delete);
        run("delete of missing student fails", db, test_delete_missing_student);
    } catch (const std::exception& e) {
        std::cerr << "Could not run integration tests: " << e.what() << "\n";
        return 1;
    }
    if (failures > 0) {
        std::cerr << failures << " check(s) failed\n";
        return 1;
    }
    std::cout << "All integration tests passed.\n";
    return 0;
}
