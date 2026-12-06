#include "AmericanCallOption.h"
#include <stdexcept>

AmericanCallOption::AmericanCallOption(double expiry, double strike)
    : AmericanOption(expiry), _strike(strike) {
    if (strike < 0.0)
        throw std::invalid_argument("AmericanCallOption: strike must be nonnegative");
}

double AmericanCallOption::payoff(double z) const { return z >= _strike ? z - _strike : 0.0; }
