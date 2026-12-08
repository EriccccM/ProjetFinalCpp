T=${1:-test1}
g++ -std=c++17 -I"Part 1 Black-Scholes Model" -I"Part 2 The Cox-Ross-Rubinstein model" -I"Part 3 Path dependent options and MC" -I"Part 4 Back to CRR" $T.cpp "Part 1 Black-Scholes Model"/*.cpp "Part 2 The Cox-Ross-Rubinstein model"/*.cpp "Part 3 Path dependent options and MC"/*.cpp "Part 4 Back to CRR"/*.cpp -o $T && ./$T
