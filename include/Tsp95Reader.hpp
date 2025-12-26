#pragma once
#include <string>
#include <vector>

struct TspNode {
    int id;
    double x;
    double y;
};

struct TspInstance {
    std::string name;
    std::string comment;
    int dimension;
    std::vector<std::vector<double>> distanceMatrix;
    std::vector<TspNode> coordinates;
};

class Tsp95Reader {
   public:
    static TspInstance read(const std::string& filename);
};
