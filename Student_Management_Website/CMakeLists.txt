cmake_minimum_required(VERSION 3.20)
project(StudentManagementSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Crow CONFIG REQUIRED)
find_package(unofficial-sqlite3 CONFIG REQUIRED)

add_executable(student_manager src/main.cpp)
target_link_libraries(student_manager PRIVATE Crow::Crow unofficial::sqlite3::sqlite3)

if(WIN32)
    target_link_libraries(student_manager PRIVATE ws2_32)
endif()

file(COPY ${CMAKE_SOURCE_DIR}/public DESTINATION ${CMAKE_BINARY_DIR})
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/data)
