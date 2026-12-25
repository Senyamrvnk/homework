cmake_minimum_required(VERSION 3.20)

project(homework)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(List_tests
        List.cpp
        "List Test.cpp"
)
