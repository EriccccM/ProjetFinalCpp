#pragma once
#include <random>

class MT {
private:
    std::mt19937 _gen;
    std::uniform_real_distribution<double> _unif;
    std::normal_distribution<double> _norm;

    MT();
    MT(const MT&) = delete;
    MT& operator=(const MT&) = delete;
    static MT& instance();

public:
    static double rand_unif();
    static double rand_norm();
};
