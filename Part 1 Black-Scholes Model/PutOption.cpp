#include "PutOption.h"

PutOption::PutOption(double expiry, double strike)
    : EuropeanVanillaOption(expiry, strike), _k(strike) {}

double PutOption::payoff(double z) const { return _k >= z ? _k - z : 0.0; }

EuropeanVanillaOption::optionType PutOption::GetOptionType() const {
    return optionType::put;
}
