#include "AmericanPutOption.h"
#include <stdexcept>

AmericanPutOption::AmericanPutOption(double expiry, double strike)
    : AmericanOption(expiry), _strike(strike) {
    if (strike < 0.0)
        throw std::invalid_argument("AmericanPutOption: strike must be nonnegative");
}

double AmericanPutOption::payoff(double z) const { return _strike >= z ? _strike - z : 0.0; }
