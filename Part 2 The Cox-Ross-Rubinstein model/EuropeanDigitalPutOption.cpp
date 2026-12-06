#include "EuropeanDigitalPutOption.h"

EuropeanDigitalPutOption::EuropeanDigitalPutOption(double expiry, double strike)
    : EuropeanDigitalOption(expiry, strike), _k(strike) {}

double EuropeanDigitalPutOption::payoff(double z) const { return z <= _k ? 1.0 : 0.0; }

EuropeanDigitalOption::optionType EuropeanDigitalPutOption::GetOptionType() const {
    return optionType::put;
}
