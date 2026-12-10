#include "database.hpp"
#include <iostream>
#include <limits>
#include <string>

void showMenu() {
    std::cout << "\n===== STUDENT INFORMATION SYSTEM =====\n";
    std::cout << "1. Add student\n";
    std::cout << "2. List students\n";
    std::cout << "3. Update student\n";
    std::cout << "4. Delete student\n";
    std::cout << "0. Exit\n";
    std::cout << "Choose: ";
}

int main() {
    try {
        const char* host = std::getenv("DB_HOST");
        const char* user = std::getenv("POSTGRES_USER");
        const char* password = std::getenv("POSTGRES_PASSWORD");
        const char* database = std::getenv("POSTGRES_DB");

        std::string connectionString =
            "host=" + std::string(host ? host : "localhost") +
            " user=" + std::string(user ? user : "sis_user") +
            " password=" + std::string(password ? password : "change_me") +
            " dbname=" + std::string(database ? database : "sis_db");

        Database db(connectionString);
        int choice;

        do {
            showMenu();

            if (!(std::cin >> choice)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid input.\n";
                continue;
            }

            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            try {
                if (choice == 1) {
                    Student student{};
                    std::cout << "Name: ";
                    std::getline(std::cin, student.name);
                    std::cout << "Email: ";
                    std::getline(std::cin, student.email);
                    std::cout << "Major: ";
                    std::getline(std::cin, student.major);

                    if (student.name.empty() || student.email.empty() ||
                        student.major.empty()) {
                        std::cout << "All fields are required.\n";
                        continue;
                    }

                    db.addStudent(student);
                    std::cout << "Student added.\n";
                }
                else if (choice == 2) {
                    auto students = db.getStudents();

                    for (const auto& student : students) {
                        std::cout << student.id << " | "
                                  << student.name << " | "
                                  << student.email << " | "
                                  << student.major << '\n';
                    }

                    if (students.empty()) {
                        std::cout << "No students found.\n";
                    }
                }
                else if (choice == 3) {
                    Student student{};
                    std::cout << "Student ID: ";
                    std::cin >> student.id;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    std::cout << "New name: ";
                    std::getline(std::cin, student.name);
                    std::cout << "New email: ";
                    std::getline(std::cin, student.email);
                    std::cout << "New major: ";
                    std::getline(std::cin, student.major);

                    if (student.name.empty() || student.email.empty() ||
                        student.major.empty()) {
                        std::cout << "All fields are required.\n";
                        continue;
                    }

                    db.updateStudent(student);
                    std::cout << "Student updated.\n";
                }
                else if (choice == 4) {
                    int id;
                    std::cout << "Student ID: ";
                    std::cin >> id;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

                    db.deleteStudent(id);
                    std::cout << "Student deleted.\n";
                }
                else if (choice != 0) {
                    std::cout << "Invalid choice.\n";
                }
            }
            catch (const std::exception& error) {
                std::cerr << "Operation failed: " << error.what() << '\n';
            }

        } while (choice != 0);

    }
    catch (const std::exception& error) {
        std::cerr << "Application error: " << error.what() << '\n';
        return 1;
    }

    return 0;
}
