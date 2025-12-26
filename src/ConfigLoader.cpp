#include "ConfigLoader.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

#include "Utils.hpp"

AcoConfig ConfigLoader::load(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open config file: " + filepath);
    }

    AcoConfig config;
    std::string line;

    while (std::getline(file, line)) {
        line = Utils::trim(line);
        if (line.empty() || line[0] == '#') continue;

        size_t eqPos = line.find('=');
        if (eqPos != std::string::npos) {
            std::string key = Utils::trim(line.substr(0, eqPos));
            std::string value = Utils::trim(line.substr(eqPos + 1));

            size_t commentPos = value.find('#');
            if (commentPos != std::string::npos) {
                value = Utils::trim(value.substr(0, commentPos));
            }

            try {
                if (key == "N_ANTS")
                    config.nAnts = std::stoi(value);
                else if (key == "N_BEST")
                    config.nBest = std::stoi(value);
                else if (key == "N_ITERATIONS")
                    config.nIterations = std::stoi(value);
                else if (key == "ALPHA")
                    config.alpha = std::stod(value);
                else if (key == "BETA")
                    config.beta = std::stod(value);
                else if (key == "EVAPORATION")
                    config.evaporation = std::stod(value);
                else if (key == "INITIAL_PHEROMONES")
                    config.initialPheromones = std::stod(value);
            }
            catch (...) {
                std::cerr << "Warning: Failed to parse value for key: " << key << std::endl;
            }
        }
    }

    return config;
}
