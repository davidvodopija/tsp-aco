#include "SolutionLoader.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

#include "Utils.hpp"

std::map<std::string, double> SolutionLoader::load(const std::string& filepath) {
    std::map<std::string, double> solutions;
    std::ifstream file(filepath);

    if (!file.is_open()) {
        throw std::runtime_error("Could not open solutions file: " + filepath);
    }
    std::string line;

    while (std::getline(file, line)) {
        line = Utils::trim(line);
        if (line.empty() || line[0] == '#') continue;

        size_t colonPos = line.find(':');
        if (colonPos != std::string::npos) {
            std::string key = Utils::trim(line.substr(0, colonPos));
            std::string valStr = Utils::trim(line.substr(colonPos + 1));

            try {
                double value = std::stod(valStr);
                solutions[key] = value;
            }
            catch (...) {
                std::cerr << "Warning: Could not parse value for problem '" << key << "'" << std::endl;
            }
        }
    }

    return solutions;
}