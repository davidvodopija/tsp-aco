#include <filesystem>
#include <iostream>
#include <sstream>

#include "AntColony.hpp"
#include "ConfigLoader.hpp"
#include "SolutionLoader.hpp"
#include "Tsp95Reader.hpp"

void printResultHeader() {
    std::cout << "--------------------------------------------------------------------------------------\n";
    std::cout << std::left << std::setw(15) << "PROBLEM" << std::setw(8) << "NODES" << std::setw(12) << "OPTIMAL"
              << std::setw(12) << "MY RESULT" << std::setw(10) << "GAP (%)" << std::endl;
    std::cout << "--------------------------------------------------------------------------------------\n";
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <config_file> <data_folder> <solution_file>\n";
        return 1;
    }

    std::string configPath = argv[1];
    std::string folderPath = argv[2];
    std::string solutionsPath = argv[3];

    try {
        AcoConfig config = ConfigLoader::load(configPath);
        auto solutionsMap = SolutionLoader::load(solutionsPath);

        if (!std::filesystem::exists(folderPath) || !std::filesystem::is_directory(folderPath)) {
            std::cerr << "Error: Directory does not exist: " << folderPath << std::endl;
            return 1;
        }

        printResultHeader();

        for (const auto& entry : std::filesystem::directory_iterator(folderPath)) {
            if (entry.path().extension() == ".tsp") {
                std::string filePath = entry.path().string();
                std::string problemName = entry.path().stem().string();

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

                    std::string optimalStr = "-";
                    std::string gapStr = "-";
                    if (solutionsMap.find(problemName) != solutionsMap.end()) {
                        double optimal = solutionsMap[problemName];
                        double gap = ((result - optimal) / optimal) * 100.0;

                        std::stringstream ssOpt, ssGap;
                        ssOpt << (int)optimal;
                        ssGap << std::fixed << std::setprecision(2) << gap << "%";

                        optimalStr = ssOpt.str();
                        gapStr = ssGap.str();
                    }

                    std::cout << std::left << std::setw(15) << instance.name << std::setw(8) << instance.dimension
                              << std::setw(12) << optimalStr << std::setw(12) << std::fixed << std::setprecision(2)
                              << result << std::setw(10) << gapStr << std::endl;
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