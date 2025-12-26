#include "AntColony.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

#include "Utils.hpp"

AntColony::AntColony(const std::vector<std::vector<double>>& distances,
                     int nAnts,
                     int nBest,
                     int nIterations,
                     double alpha,
                     double beta,
                     double evaporation,
                     double initialPheromones)
    : distances(distances)
    , nAnts(nAnts)
    , nBest(nBest)
    , nIterations(nIterations)
    , alpha(alpha)
    , beta(beta)
    , evaporation(evaporation)
    , initialPheromones(initialPheromones) {
    numCities = distances.size();
    pheromones.resize(numCities, std::vector<double>(numCities, this->initialPheromones));

    heuristics.resize(numCities, std::vector<double>(numCities));
    for (int i = 0; i < numCities; ++i) {
        for (int j = 0; j < numCities; ++j) {
            if (i != j) {
                heuristics[i][j] = std::pow(1.0 / distances[i][j], beta);
            }
        }
    }
}

double AntColony::run() {
    Path bestPath;
    bestPath.distance = std::numeric_limits<double>::max();

    for (int i = 0; i < nIterations; ++i) {
        std::vector<Path> paths;

        for (int a = 0; a < nAnts; ++a) {
            paths.push_back(generatePath(0));
        }

        std::sort(paths.begin(), paths.end(), [](const Path& a, const Path& b) { return a.distance < b.distance; });

        if (paths[0].distance < bestPath.distance) {
            bestPath = paths[0];
        }

        updatePheromones(paths);
    }

    return bestPath.distance;
}

AntColony::Path AntColony::generatePath(int startNode) {
    Path path;
    path.route.push_back(startNode);
    path.distance = 0.0;

    std::vector<bool> visited(numCities, false);
    visited[startNode] = true;
    int curr = startNode;

    // std::cout << numCities << std::endl;

    for (int i = 0; i < numCities - 1; ++i) {
        int next = selectNextCity(curr, visited);
        path.distance += distances[curr][next];
        path.route.push_back(next);
        visited[next] = true;
        curr = next;
    }

    path.distance += distances[curr][startNode];
    path.route.push_back(startNode);

    return path;
}

int AntColony::selectNextCity(int currentCity, const std::vector<bool>& visited) {
    std::vector<double> probs(numCities, 0.0);
    double sumProbs = 0.0;

    for (int i = 0; i < numCities; ++i) {
        if (!visited[i]) {
            double pheromone = std::pow(pheromones[currentCity][i], alpha);
            probs[i] = pheromone * heuristics[currentCity][i];

            sumProbs += probs[i];
        }
    }

    double r = Utils::randomDouble(0.0, sumProbs);
    double currentSum = 0.0;

    for (int i = 0; i < numCities; ++i) {
        if (!visited[i]) {
            currentSum += probs[i];
            if (currentSum >= r) return i;
        }
    }
    // std::cout << currentSum << " " << r << std::endl;
    assert(false);
}

void AntColony::updatePheromones(const std::vector<Path>& paths) {
    assert(paths.size() >= nBest);

    for (int i = 0; i < numCities; ++i) {
        for (int j = 0; j < numCities; ++j) {
            pheromones[i][j] *= evaporation;
        }
    }

    for (int k = 0; k < nBest; ++k) {
        double deposit = 1.0 / paths[k].distance;
        const auto& route = paths[k].route;
        for (size_t i = 0; i < route.size() - 1; ++i) {
            int x = route[i];
            int y = route[i + 1];
            pheromones[x][y] += deposit;
            pheromones[y][x] += deposit;  // EUC_2D problems are always symetrical, which is why this is valid; For
                                          // supporting other problem formats, this needs to be refactored
        }
    }
}