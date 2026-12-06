#pragma once
#include "EuropeanDigitalOption.h"

class EuropeanDigitalCallOption : public EuropeanDigitalOption {
private:
    double _k;

public:
    EuropeanDigitalCallOption(double expiry, double strike);
    double payoff(double z) const override;
    optionType GetOptionType() const override;
};
