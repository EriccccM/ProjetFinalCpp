#include "CallOption.h"

CallOption::CallOption(double expiry, double strike)
    : EuropeanVanillaOption(expiry, strike), _k(strike) {}

double CallOption::payoff(double z) const { return z >= _k ? z - _k : 0.0; }

EuropeanVanillaOption::optionType CallOption::GetOptionType() const {
    return optionType::call;
}
