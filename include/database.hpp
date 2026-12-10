#ifndef DATABASE_HPP
#define DATABASE_HPP

#include "student.hpp"
#include <pqxx/pqxx>
#include <vector>
#include <string>

class Database {
private:
    pqxx::connection connection;

public:
    Database(const std::string& connectionString);

    void addStudent(const Student& student);
    std::vector<Student> getStudents();
    void updateStudent(const Student& student);
    void deleteStudent(int id);
};

#endif