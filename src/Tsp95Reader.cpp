#include "Tsp95Reader.hpp"

#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>

#include "Utils.hpp"

TspInstance Tsp95Reader::read(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) throw std::runtime_error("Could not open file: " + filename);

    TspInstance instance;
    std::string line;
    bool coordSection = false;
    std::string edgeWeightType = "";

    while (std::getline(file, line)) {
        line = Utils::trim(line);
        if (line.empty() || line == "EOF") continue;

        if (!coordSection) {
            if (line.find("NODE_COORD_SECTION") != std::string::npos) {
                coordSection = true;
                if (edgeWeightType != "EUC_2D") {
                    throw std::runtime_error("Unsupported format: " + edgeWeightType + " (Only EUC_2D allowed)");
                }
                continue;
            }

            size_t colonPos = line.find(':');
            if (colonPos != std::string::npos) {
                std::string key = Utils::trim(line.substr(0, colonPos));
                std::string value = Utils::trim(line.substr(colonPos + 1));

                if (key == "NAME")
                    instance.name = value;
                else if (key == "COMMENT")
                    instance.comment = value;
                else if (key == "DIMENSION")
                    instance.dimension = std::stoi(value);
                else if (key == "EDGE_WEIGHT_TYPE")
                    edgeWeightType = value;
            }
        }
        else {
            std::stringstream ss(line);
            TspNode node;
            if (ss >> node.id >> node.x >> node.y) {
                instance.coordinates.push_back(node);
            }
        }
    }

    if (instance.coordinates.size() != instance.dimension) {
        std::cerr << "Warning: Dimension mismatch in header vs data!" << std::endl;
    }

    int n = instance.coordinates.size();
    instance.distanceMatrix.resize(n, std::vector<double>(n));

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            instance.distanceMatrix[i][j] = Utils::euclideanDistance(instance.coordinates[i].x,
                                                                     instance.coordinates[i].y,
                                                                     instance.coordinates[j].x,
                                                                     instance.coordinates[j].y);
        }
    }

    return instance;
}