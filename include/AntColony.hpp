#pragma once
#include <vector>

class AntColony {
   public:
    AntColony(const std::vector<std::vector<double>>& distances,
              int nAnts,
              int nBest,
              int nIterations,
              double alpha,
              double beta,
              double evaporation,
              double initialPheromones);

    double run();

   private:
    std::vector<std::vector<double>> distances;
    std::vector<std::vector<double>> pheromones;
    std::vector<std::vector<double>> heuristics;
    int nAnts, nBest, nIterations;
    double alpha, beta, evaporation, initialPheromones;
    int numCities;

    struct Path {
        std::vector<int> route;
        double distance;
    };

    Path generatePath(int startNode);
    int selectNextCity(int currentCity, const std::vector<bool>& visited);
    void updatePheromones(const std::vector<Path>& paths);
};