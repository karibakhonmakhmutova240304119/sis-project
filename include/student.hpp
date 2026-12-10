#ifndef STUDENT_HPP
#define STUDENT_HPP

#include <string>

struct Student {
    int id = 0;
    std::string name;
    std::string surname;
    std::string dept;
    std::string email;
};

#endif