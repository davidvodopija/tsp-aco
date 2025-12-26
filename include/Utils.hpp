#pragma once
#include <cmath>
#include <string>


class Utils {
   public:
    static std::string trim(const std::string& str);

    static double euclideanDistance(double x1, double y1, double x2, double y2) {
        double dx = x1 - x2;
        double dy = y1 - y2;
        return std::sqrt(dx * dx + dy * dy);
    }
};