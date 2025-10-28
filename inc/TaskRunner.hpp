#pragma once
#include <string>
#include <filesystem>
#include <vector>

namespace fs = std::filesystem;


std::vector<std::string> read_problems_from_directory(const std::string &dir_to_search) {
    std::vector<std::string> problems;
    for (auto const& entry : fs::directory_iterator(dir_to_search)) {
        if (entry.is_directory() && entry.path().filename().string() != "CMakeFiles") {
            problems.push_back(entry.path().filename().string());
        }
    }

    return problems;
}

std::vector<std::string> read_executables_from_directory(const std::string &dir_to_search) {
    std::vector<std::string> executables;
    for (auto const& entry : fs::directory_iterator(dir_to_search)) {
        if (entry.is_regular_file() && entry.path().extension().string() != "exe") {
            executables.push_back(entry.path().filename().string());
        }
    }

    return executables;
}

std::string find_build_dir() {
    for (auto const &entry: fs::directory_iterator(fs::current_path())) {
        if (entry.is_directory() && entry.path().filename().string().find("build") != std::string::npos) {
            return entry.path().string();
        }
    }

    return {};
}
