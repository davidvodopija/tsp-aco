#include <filesystem>
#include <iostream>

#include "AntColony.hpp"
#include "ConfigLoader.hpp"
#include "Tsp95Reader.hpp"

void printResultHeader() {
    std::cout << "------------------------------------------------------------------------\n";
    std::cout << std::left << std::setw(20) << "PROBLEM" << std::setw(10) << "NODES" << std::setw(15) << "BEST DIST"
              << "COMMENT" << "\n";
    std::cout << "------------------------------------------------------------------------\n";
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <config_file> <data_folder>\n";
        return 1;
    }

    std::string configPath = argv[1];
    std::string folderPath = argv[2];

    try {
        AcoConfig config = ConfigLoader::load(configPath);

        if (!std::filesystem::exists(folderPath) || !std::filesystem::is_directory(folderPath)) {
            std::cerr << "Error: Directory does not exist: " << folderPath << std::endl;
            return 1;
        }

        printResultHeader();

        for (const auto& entry : std::filesystem::directory_iterator(folderPath)) {
            if (entry.path().extension() == ".tsp") {
                std::string filePath = entry.path().string();

                try {
                    TspInstance instance = Tsp95Reader::read(filePath);

                    AntColony ac(instance.distanceMatrix,
                                 config.nAnts,
                                 config.nBest,
                                 config.nIterations,
                                 config.alpha,
                                 config.beta,
                                 config.evaporation,
                                 config.initialPheromones);
                    double result = ac.run();

                    std::cout << std::left << std::setw(20) << instance.name << std::setw(10) << instance.dimension
                              << std::setw(15) << std::fixed << std::setprecision(2) << result << instance.comment
                              << std::endl;
                }
                catch (const std::exception& ex) {
                    std::cerr << " [ERROR] " << entry.path().filename() << ": " << ex.what() << std::endl;
                }
            }
        }
        std::cout << "------------------------------------------------------------------------\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Critical Error: " << e.what() << std::endl;
        return 1;
    }
}