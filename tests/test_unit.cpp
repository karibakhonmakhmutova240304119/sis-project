// Unit tests: they test the real code from src/ and need no database.
#include "student.hpp"
#include "validation.hpp"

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

static void run(const char* name, void (*test)()) {
    const int before = failures;
    test();
    std::cout << (failures == before ? "[PASS] " : "[FAIL] ") << name << "\n";
}

static void test_email_valid() {
    CHECK(validation::isValidEmail("ali@school.edu"));
    CHECK(validation::isValidEmail("test.user+tag@domain.com"));
    CHECK(validation::isValidEmail("a_b-c@sub.domain.org"));
}

static void test_email_invalid() {
    CHECK(!validation::isValidEmail(""));
    CHECK(!validation::isValidEmail("invalid"));
    CHECK(!validation::isValidEmail("@domain.com"));
    CHECK(!validation::isValidEmail("user@"));
    CHECK(!validation::isValidEmail("user@domain"));
    CHECK(!validation::isValidEmail("us er@domain.com"));
}

static void test_id_valid() {
    int id = 0;
    CHECK(validation::parseId("1", id) && id == 1);
    CHECK(validation::parseId("1001", id) && id == 1001);
    CHECK(validation::parseId("2147483647", id) && id == 2147483647);
}

static void test_id_rejects_non_numbers() {
    int id = 0;
    CHECK(!validation::parseId("", id));
    CHECK(!validation::parseId("abc", id));
    CHECK(!validation::parseId("12a", id));
    CHECK(!validation::parseId("1.5", id));
    CHECK(!validation::parseId(" 7", id));
}

static void test_id_rejects_out_of_range() {
    int id = 0;
    CHECK(!validation::parseId("0", id));
    CHECK(!validation::parseId("-5", id));
    CHECK(!validation::parseId("2147483648", id));
    CHECK(!validation::parseId("99999999999999", id));
}

static void test_id_unchanged_on_failure() {
    int id = 42;
    CHECK(!validation::parseId("oops", id));
    CHECK(id == 42);
}

static void test_text_valid() {
    CHECK(validation::isValidText("Ali", 100));
    CHECK(validation::isValidText("Computer Engineering", 50));
}

static void test_text_empty_or_blank() {
    CHECK(!validation::isValidText("", 100));
    CHECK(!validation::isValidText("   ", 100));
}

static void test_text_too_long() {
    CHECK(validation::isValidText(std::string(50, 'a'), 50));
    CHECK(!validation::isValidText(std::string(51, 'a'), 50));
}

static void test_student_defaults() {
    Student s;
    CHECK(s.id == 0);
    CHECK(s.name.empty() && s.surname.empty() && s.dept.empty() && s.email.empty());
}

int main() {
    std::cout << "Running unit tests...\n";
    run("email: valid addresses", test_email_valid);
    run("email: invalid addresses", test_email_invalid);
    run("id: valid numbers", test_id_valid);
    run("id: rejects non-numbers", test_id_rejects_non_numbers);
    run("id: rejects out of range", test_id_rejects_out_of_range);
    run("id: output unchanged on failure", test_id_unchanged_on_failure);
    run("text: valid values", test_text_valid);
    run("text: empty or blank rejected", test_text_empty_or_blank);
    run("text: length limit", test_text_too_long);
    run("student: default values", test_student_defaults);

    if (failures > 0) {
        std::cerr << failures << " check(s) failed\n";
        return 1;
    }
    std::cout << "All unit tests passed.\n";
    return 0;
}
