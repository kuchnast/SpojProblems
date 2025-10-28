cmake_minimum_required(VERSION 3.28)
project(TestFramework)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(problems)

add_executable(TestFramework main.cpp
        inc/Parser.hpp
        inc/Console.hpp
        inc/CommandHandler.hpp
        inc/Handlers.hpp
        inc/TaskRunner.hpp)

find_package(Threads REQUIRED)
