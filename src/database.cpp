#include "database.hpp"
#include <stdexcept>

Database::Database(const std::string& connectionString)
    : connection(connectionString) {
    pqxx::work transaction(connection);
    transaction.exec(
        "CREATE TABLE IF NOT EXISTS students ("
        "id SERIAL PRIMARY KEY,"
        "name VARCHAR(100) NOT NULL,"
        "email VARCHAR(150) UNIQUE NOT NULL,"
        "major VARCHAR(100) NOT NULL)"
    );
    transaction.commit();
}

void Database::addStudent(const Student& student) {
    pqxx::work transaction(connection);
    transaction.exec_params(
        "INSERT INTO students (name, email, major) VALUES ($1, $2, $3)",
        student.name,
        student.email,
        student.major
    );
    transaction.commit();
}

std::vector<Student> Database::getStudents() {
    pqxx::work transaction(connection);
    auto result = transaction.exec(
        "SELECT id, name, email, major FROM students ORDER BY id"
    );

    std::vector<Student> students;

    for (const auto& row : result) {
        students.push_back({
            row["id"].as<int>(),
            row["name"].as<std::string>(),
            row["email"].as<std::string>(),
            row["major"].as<std::string>()
        });
    }

    transaction.commit();
    return students;
}

void Database::updateStudent(const Student& student) {
    pqxx::work transaction(connection);
    auto result = transaction.exec_params(
        "UPDATE students SET name=$1, email=$2, major=$3 WHERE id=$4",
        student.name,
        student.email,
        student.major,
        student.id
    );

    if (result.affected_rows() == 0) {
        throw std::runtime_error("Student not found");
    }

    transaction.commit();
}

void Database::deleteStudent(int id) {
    pqxx::work transaction(connection);
    auto result = transaction.exec_params(
        "DELETE FROM students WHERE id=$1",
        id
    );

    if (result.affected_rows() == 0) {
        throw std::runtime_error("Student not found");
    }

    transaction.commit();
}
