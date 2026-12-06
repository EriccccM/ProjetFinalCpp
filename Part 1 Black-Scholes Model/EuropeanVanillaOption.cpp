#include "EuropeanVanillaOption.h"
#include <stdexcept>

EuropeanVanillaOption::EuropeanVanillaOption(double expiry, double strike)
    : Option(expiry), _strike(strike) {
    if (strike < 0.0)
        throw std::invalid_argument("EuropeanVanillaOption: strike must be nonnegative");
}
