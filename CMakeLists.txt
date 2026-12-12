cmake_minimum_required(VERSION 3.16)
project(SIS CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

# Shared code used by the app and by the tests
add_library(sis_core STATIC
    src/database.cpp
    src/validation.cpp
)
target_include_directories(sis_core PUBLIC include)
target_link_libraries(sis_core PUBLIC PkgConfig::PQXX)

# Main application: the CLI is called "sis"
add_executable(sis src/main.cpp)
target_link_libraries(sis PRIVATE sis_core)

# Tests
enable_testing()

add_executable(sis_unit_tests tests/test_unit.cpp)
target_link_libraries(sis_unit_tests PRIVATE sis_core)
add_test(NAME unit_tests COMMAND sis_unit_tests)

add_executable(sis_integration_tests tests/test_integration.cpp)
target_link_libraries(sis_integration_tests PRIVATE sis_core)
add_test(NAME integration_tests COMMAND sis_integration_tests)
# Exit code 77 = skipped (no database configured)
set_tests_properties(integration_tests PROPERTIES SKIP_RETURN_CODE 77)
