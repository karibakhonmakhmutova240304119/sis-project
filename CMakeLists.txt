cmake_minimum_required(VERSION 3.16)
project(SIS)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_executable(sis_app
    src/main.cpp
    src/student.cpp
    src/database.cpp
)

target_include_directories(sis_app PRIVATE include)
target_link_libraries(sis_app PRIVATE PkgConfig::PQXX)
