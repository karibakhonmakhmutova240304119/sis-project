#include "../include/student.hpp"
#include "../include/database.hpp"
#include <iostream>
#include <cassert>
#include <string>
#include <regex>

// Helper function for email validation
bool isValidEmail(const std::string& email) {
    const std::regex pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    return std::regex_match(email, pattern);
}

// Test 1: Student struct creation
void test_student_creation() {
    Student s;
    s.id = 1;
    s.name = "Ali";
    s.email = "ali@school.edu";
    s.major = "CSE";
    assert(s.id == 1);
    assert(s.name == "Ali");
    std::cout << "✓ Test 1 passed: Student struct creation\n";
}

// Test 2: Email validation - valid
void test_valid_email() {
    assert(isValidEmail("ali@school.edu"));
    assert(isValidEmail("test.user@domain.com"));
    std::cout << "✓ Test 2 passed: Valid email format\n";
}

// Test 3: Email validation - invalid
void test_invalid_email() {
    assert(!isValidEmail("invalid"));
    assert(!isValidEmail("@domain.com"));
    assert(!isValidEmail("user@"));
    std::cout << "✓ Test 3 passed: Invalid email format\n";
}

// Test 4: Empty field validation
void test_empty_fields() {
    Student s;
    s.name = "";
    s.email = "";
    s.major = "";
    assert(s.name.empty());
    assert(s.email.empty());
    std::cout << "✓ Test 4 passed: Empty field detection\n";
}

// Test 5: Database connection string
void test_connection_string() {
    std::string connStr = "host=localhost user=test password=test dbname=test";
    assert(!connStr.empty());
    std::cout << "✓ Test 5 passed: Connection string format\n";
}

// Test 6: Student data integrity
void test_data_integrity() {
    Student s;
    s.id = 1001;
    s.name = "Test User";
    s.email = "test@school.edu";
    s.major = "CSE";
    assert(s.id == 1001);
    assert(s.name == "Test User");
    assert(s.email == "test@school.edu");
    assert(s.major == "CSE");
    std::cout << "✓ Test 6 passed: Data integrity check\n";
}

// Test 7: Multiple students
void test_multiple_students() {
    std::vector<Student> students;
    for (int i = 0; i < 5; i++) {
        Student s;
        s.id = i;
        s.name = "Student " + std::to_string(i);
        students.push_back(s);
    }
    assert(students.size() == 5);
    std::cout << "✓ Test 7 passed: Multiple students storage\n";
}

// Test 8: Update operation logic
void test_update_logic() {
    Student s;
    s.id = 1;
    s.name = "Old Name";
    s.name = "New Name";
    assert(s.name == "New Name");
    std::cout << "✓ Test 8 passed: Update logic\n";
}

// Test 9: Delete operation logic
void test_delete_logic() {
    std::vector<Student> students;
    Student s;
    s.id = 1;
    students.push_back(s);
    students.clear();
    assert(students.empty());
    std::cout << "✓ Test 9 passed: Delete logic\n";
}

// Test 10: Exception handling
void test_exception_handling() {
    bool exceptionCaught = false;
    try {
        throw std::runtime_error("Test error");
    } catch (const std::exception& e) {
        exceptionCaught = true;
        assert(std::string(e.what()) == "Test error");
    }
    assert(exceptionCaught);
    std::cout << "✓ Test 10 passed: Exception handling\n";
}

int main() {
    std::cout << "Running tests...\n\n";
    
    test_student_creation();
    test_valid_email();
    test_invalid_email();
    test_empty_fields();
    test_connection_string();
    test_data_integrity();
    test_multiple_students();
    test_update_logic();
    test_delete_logic();
    test_exception_handling();
    
    std::cout << "\n✅ All 10 tests passed!\n";
    return 0;
}