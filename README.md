
# Ant Colony Optimization (ACO) for TSP

A high-performance C++17 implementation of the **Ant Colony Optimization** algorithm designed to solve the Traveling Salesperson Problem (TSP). This solver supports the standard **TSPLIB95** format (EUC_2D) and includes a built-in benchmarking tool to compare results against known optimal solutions.

## Features

*   **TSPLIB Support:** robust parsing of standard `.tsp` files (EUC_2D).
*   **Modular Architecture:** Separation of concerns using modern C++ design patterns (Solver, Config Loader, Data Reader).
*   **Configurable:** Algorithm hyperparameters (Alpha, Beta, Evaporation) are tuned via an external configuration file.
*   **Benchmarking:** Automatic calculation of the "Gap" percentage against optimal solutions (`solutions.txt`).
*   **Performance:** written in C++17, utilizing `std::filesystem` and optimized vector operations.

## Build Instructions

### Prerequisites
*   **CMake** (3.10 or higher)
*   **C++ Compiler** supporting C++17 (Clang, GCC, or MSVC)

### Unix / Linux / macOS
```bash
mkdir build
cd build
cmake ..
make
```

### Windows (MinGW / Clang)
If you are using MinGW with Clang (as per the project defaults):

```bash
mkdir build
cd build
cmake -G "MinGW Makefiles" -DCMAKE_CXX_COMPILER=clang++ ..
make
```

## Usage

The application requires three arguments:
1.  Path to the **configuration file**.
2.  Path to the **directory** containing `.tsp` files.
3.  Path to the **solutions file** (for gap calculation).

```bash
# Example run from the build directory
./tsp_solver.exe ../config.cfg ../data/ ../data/solutions.txt
```

## Configuration

The algorithm behavior is controlled via `config.cfg`. The current logic uses a greedy-heavy approach (`BETA=5`) with rapid evaporation (`0.9`) to converge quickly on larger datasets.

```ini
N_ANTS = 100                # Number of ants per iteration
N_BEST = 2                  # Elite ants that deposit pheromones (Rank-based)
N_ITERATIONS = 1000         # Maximum number of iterations
ALPHA = 1.0                 # Pheromone importance
BETA = 5.0                  # Heuristic importance (Inverse Distance)
EVAPORATION = 0.9           # Pheromone retention rate (0.9 = 10% evaporation per step)
INITIAL_PHEROMONES = 0.0001 # Initial pheromone deposit
```

## Benchmark Results

The following results were obtained using the configuration above. The **Gap** represents the deviation from the known optimal solution (0% is optimal).

| Problem | Nodes | Optimal | My Result | Gap (%) |
| :--- | :--- | :--- | :--- | :--- |
| **lin105** | 105 | 14,379 | 14,488.54 | **0.76%** |
| **kroB100** | 100 | 22,141 | 22,345.48 | **0.92%** |
| **ch150** | 150 | 6,528 | 6,632.12 | **1.60%** |
| **pr144** | 144 | 58,537 | 59,544.67 | **1.72%** |
| **ch130** | 130 | 6,110 | 6,216.84 | **1.75%** |
| **bier127** | 127 | 118,282 | 120,850.00 | **2.17%** |
| **pr124** | 124 | 59,030 | 60,406.08 | **2.33%** |
| **berlin52** | 52 | 7,542 | 7,762.65 | **2.93%** |
| **pr152** | 152 | 73,682 | 76,169.40 | **3.38%** |
| **kroC100** | 100 | 20,749 | 21,452.62 | **3.39%** |
| **pr107** | 107 | 44,303 | 45,812.34 | **3.41%** |
| **eil51** | 51 | 426 | 441.46 | **3.63%** |
| **rat99** | 99 | 1,211 | 1,255.55 | **3.68%** |
| **rat195** | 195 | 2,323 | 2,410.77 | **3.78%** |
| **kroA150** | 150 | 26,524 | 27,580.75 | **3.98%** |
| **rd100** | 100 | 7,910 | 8,228.40 | **4.03%** |
| **eil76** | 76 | 538 | 562.88 | **4.62%** |
| **kroE100** | 100 | 22,068 | 23,089.23 | **4.63%** |
| **pr76** | 76 | 108,159 | 113,273.87 | **4.73%** |
| **d198** | 198 | 15,780 | 16,630.13 | **5.39%** |
| **pr136** | 136 | 96,772 | 103,081.81 | **6.52%** |
| **kroD100** | 100 | 21,294 | 22,694.01 | **6.57%** |
| **eil101** | 101 | 629 | 670.79 | **6.64%** |
| **st70** | 70 | 675 | 720.98 | **6.81%** |
| **kroA100** | 100 | 21,282 | 22,792.02 | **7.10%** |
| **kroB150** | 150 | 26,130 | 28,181.20 | **7.85%** |

## Project Structure

```text
tsp-aco-cpp/
├── CMakeLists.txt     # Build configuration
├── config.cfg         # Runtime settings
├── data/              # .tsp instances & solutions.txt
├── include/           # Header files
│   ├── AntColony.hpp
│   ├── ConfigLoader.hpp
│   ├── SolutionLoader.hpp
│   ├── Tsp95Reader.hpp
│   └── Utils.hpp
└── src/               # Source implementation
    ├── AntColony.cpp
    ├── ConfigLoader.cpp
    ├── SolutionLoader.cpp
    ├── Tsp95Reader.cpp
    ├── Utils.cpp
    └── main.cpp