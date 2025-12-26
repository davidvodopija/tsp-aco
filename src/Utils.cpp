#include "Utils.hpp"

std::string Utils::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (std::string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

double Utils::randomDouble(double min, double max) {
    std::uniform_real_distribution<double> dist(min, max);
    return dist(getEngine());
}

int Utils::randomInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(getEngine());
}

std::mt19937& Utils::getEngine() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    return gen;
}