#include "database.hpp"
#include <stdexcept>
#include <iostream>
#include <chrono>
#include <ctime>

static void logMessage(const std::string& level, const std::string& msg) {
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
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
        logMessage("ERROR", std::string("Add failed: ") + e.what());
        throw;
    }
}

std::vector<Student> Database::getStudents() {
    pqxx::work transaction(connection);
    auto result = transaction.exec(
        "SELECT id, name, surname, dept, email FROM students ORDER BY id"
    );

    std::vector<Student> students;
    for (const auto& row : result) {
        students.push_back({
            row["id"].as<int>(),
            row["name"].as<std::string>(),
            row["surname"].as<std::string>(),
            row["dept"].as<std::string>(),
            row["email"].as<std::string>()
        });
    }
    transaction.commit();
    return students;
}

void Database::updateStudent(const Student& student) {
    try {
        pqxx::work transaction(connection);
        auto result = transaction.exec_params(
            "UPDATE students SET name=$1, surname=$2, dept=$3, email=$4 WHERE id=$5",
            student.name, student.surname, student.dept, student.email, student.id
        );
        if (result.affected_rows() == 0) {
            throw std::runtime_error("Student not found");
        }
        transaction.commit();
        logMessage("INFO", "Student updated: id=" + std::to_string(student.id));
    } catch (const std::exception& e) {
        logMessage("ERROR", std::string("Update failed: ") + e.what());
        throw;
    }
}

void Database::deleteStudent(int id) {
    try {
        pqxx::work transaction(connection);
        auto result = transaction.exec_params("DELETE FROM students WHERE id=$1", id);
        if (result.affected_rows() == 0) {
            throw std::runtime_error("Student not found");
        }
        transaction.commit();
        logMessage("INFO", "Student deleted: id=" + std::to_string(id));
    } catch (const std::exception& e) {
        logMessage("ERROR", std::string("Delete failed: ") + e.what());
        throw;
    }
}
