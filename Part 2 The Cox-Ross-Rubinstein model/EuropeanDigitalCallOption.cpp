#include "EuropeanDigitalCallOption.h"

EuropeanDigitalCallOption::EuropeanDigitalCallOption(double expiry, double strike)
    : EuropeanDigitalOption(expiry, strike), _k(strike) {}

double EuropeanDigitalCallOption::payoff(double z) const { return z >= _k ? 1.0 : 0.0; }

EuropeanDigitalOption::optionType EuropeanDigitalCallOption::GetOptionType() const {
    return optionType::call;
}
