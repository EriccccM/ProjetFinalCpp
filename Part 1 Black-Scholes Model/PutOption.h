#pragma once
#include "EuropeanVanillaOption.h"

class PutOption : public EuropeanVanillaOption {
private:
    double _k;

public:
    PutOption(double expiry, double strike);
    double payoff(double z) const override;
    optionType GetOptionType() const override;
};
