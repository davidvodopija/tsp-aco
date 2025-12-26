#pragma once
#include <map>
#include <string>

class SolutionLoader {
   public:
    static std::map<std::string, double> load(const std::string& filepath);
};