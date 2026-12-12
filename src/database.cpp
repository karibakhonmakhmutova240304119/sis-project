#include "database.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <stdexcept>

static void logMessage(const std::string& level, const std::string& msg) {
    const auto now = std::chrono::system_clock::now();
    const auto time = std::chrono::system_clock::to_time_t(now);
    std::cerr << "[" << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S")
              << "] [" << level << "] " << msg << std::endl;
}

Database::Database(const std::string& connectionString)
    : connection(connectionString) {
    pqxx::work transaction(connection);
    transaction.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "id INT PRIMARY KEY,"
        "name VARCHAR(100) NOT NULL,"
        "surname VARCHAR(100) NOT NULL,"
        "dept VARCHAR(50) NOT NULL,"
        "email VARCHAR(150) UNIQUE NOT NULL)"
    );
    transaction.commit();
    logMessage("INFO", "Database initialized");
}

void Database::addStudent(const Student& student) {
    try {
        pqxx::work transaction(connection);
        transaction.exec_params(
            "INSERT INTO students (id, name, surname, dept, email) VALUES ($1, $2, $3, $4, $5)",
            student.id, student.name, student.surname, student.dept, student.email
        );
        transaction.commit();
        logMessage("INFO", "Student added: id=" + std::to_string(student.id));
    } catch (const std::exception& e) {
        // The transaction is rolled back automatically when it goes out of scope.
        logMessage("ERROR", std::string("Add failed (rolled back): ") + e.what());
        throw;
    }
}

std::vector<Student> Database::getStudents() {
    pqxx::work transaction(connection);
    const auto result = transaction.exec(
        "SELECT id, name, surname, dept, email FROM students ORDER BY id"
    );

    std::vector<Student> students;
    for (const auto& row : result) {
        Student s;
        s.id = row["id"].as<int>();
        s.name = row["name"].as<std::string>();
        s.surname = row["surname"].as<std::string>();
        s.dept = row["dept"].as<std::string>();
        s.email = row["email"].as<std::string>();
        students.push_back(s);
    }
    transaction.commit();
    return students;
}

void Database::updateStudent(const Student& student) {
    try {
        pqxx::work transaction(connection);
        const auto result = transaction.exec_params(
            "UPDATE students SET "
            "name = COALESCE(NULLIF($1::text, ''), name), "
            "surname = COALESCE(NULLIF($2::text, ''), surname), "
            "dept = COALESCE(NULLIF($3::text, ''), dept), "
            "email = COALESCE(NULLIF($4::text, ''), email) "
            "WHERE id = $5",
            student.name, student.surname, student.dept, student.email, student.id
        );
        if (result.affected_rows() == 0) {
            throw std::runtime_error("Student not found");
        }
        transaction.commit();
        logMessage("INFO", "Student updated: id=" + std::to_string(student.id));
    } catch (const std::exception& e) {
        logMessage("ERROR", std::string("Update failed (rolled back): ") + e.what());
        throw;
    }
}

void Database::deleteStudent(int id) {
    try {
        pqxx::work transaction(connection);
        const auto result = transaction.exec_params("DELETE FROM students WHERE id = $1", id);
        if (result.affected_rows() == 0) {
            throw std::runtime_error("Student not found");
        }
        transaction.commit();
        logMessage("INFO", "Student deleted: id=" + std::to_string(id));
    } catch (const std::exception& e) {
        logMessage("ERROR", std::string("Delete failed (rolled back): ") + e.what());
        throw;
    }
}
