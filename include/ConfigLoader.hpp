#pragma once
#include <map>
#include <ostream>
#include <string>

struct AcoConfig {
    int nAnts = 30;
    int nBest = 5;
    int nIterations = 100;
    double alpha = 1.0;
    double beta = 2.0;
    double evaporation = 0.95;
    double initialPheromones = 0.1;
};

class ConfigLoader {
   public:
    static AcoConfig load(const std::string& filepath);
};