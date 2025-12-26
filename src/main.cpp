#include <iostream>

#include "ConfigLoader.hpp"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <config_file>\n";
        return 1;
    }

    AcoConfig config = ConfigLoader::load(argv[1]);
}