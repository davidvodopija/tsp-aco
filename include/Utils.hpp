#pragma once
#include <cmath>
#include <random>
#include <string>

class Utils {
   public:
    static std::string trim(const std::string& str);

    static double euclideanDistance(double x1, double y1, double x2, double y2) {
        double dx = x1 - x2;
        double dy = y1 - y2;
        return std::sqrt(dx * dx + dy * dy);
    }

    static double randomDouble(double min, double max);

    static int randomInt(int min, int max);

   private:
    static std::mt19937& getEngine();
};