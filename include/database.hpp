#ifndef DATABASE_HPP
#define DATABASE_HPP

#include "student.hpp"
#include <pqxx/pqxx>
#include <string>
#include <vector>

class Database {
private:
    pqxx::connection connection;

public:
    explicit Database(const std::string& connectionString);

    void addStudent(const Student& student);
    std::vector<Student> getStudents();

    // Empty string fields in `student` mean "keep the current value".
    void updateStudent(const Student& student);
    void deleteStudent(int id);
};

#endif
