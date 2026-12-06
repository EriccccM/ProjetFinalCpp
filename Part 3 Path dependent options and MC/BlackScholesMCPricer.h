#pragma once
#include "Option.h"
#include <vector>

class BlackScholesMCPricer {
private:
    Option* _option;
    double _S0;
    double _r;
    double _sigma;
    int _nbPaths;
    double _mean;   // moyenne courante des payoffs (non actualises)
    double _m2;     // somme des carres des ecarts (Welford)

public:
    BlackScholesMCPricer(Option* option, double initial_price,
                         double interest_rate, double volatility);

    int getNbPaths() const;
    void generate(int nb_paths);
    double operator()() const;
    std::vector<double> confidenceInterval() const;
};
