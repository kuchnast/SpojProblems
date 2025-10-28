#pragma once

#include <algorithm>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include "CommandHandler.hpp"
#include "TaskRunner.hpp"

namespace fs = std::filesystem;


struct Quitter final : CommandHandler
{
    std::string getCommandName() const override
    {
        return "quit";
    }

    void handle(const std::vector<std::string>& parameters) const override
    {
        std::ignore = parameters;
        std::cout << "Console has quit!" << std::endl;
        exit(0);
    }
};

struct TaskRunner final : CommandHandler
{
    std::string getCommandName() const override
    {
        return "run_task";
    }

    void handle(const std::vector<std::string>& parameters) const override
    {
        std::string build_dir = find_build_dir();

        if (build_dir.empty()) {
            std::cout << "Enter build directory: ";
            std::cin >> build_dir;
        }

        if (!fs::is_directory(fs::path(build_dir))) {
            std::cerr << "The path " << build_dir << " is not a directory." << std::endl;
            return;
        }

        std::string task_name;
        auto problems_names = read_problems_from_directory(build_dir + "/problems");

        if (!parameters.empty()) {
            task_name = parameters[0];
        }
        else {
            for (const auto& problem_name : problems_names) {
                std::cout << problem_name << "\n";
            }

            std::cout << "Enter task name: ";
            std::cin >> task_name;
        }

        if (std::find(problems_names.begin(), problems_names.end(), task_name) != problems_names.end()) {
            const auto task = fs::path(build_dir).append("problems").append(task_name).append(task_name + ".exe");
            std::cout << "Running task " << task << std::endl;
            system(task.string().c_str());
        }
    }
};
