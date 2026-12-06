#pragma once
#include "EuropeanVanillaOption.h"

class CallOption : public EuropeanVanillaOption {
private:
    double _k;

public:
    CallOption(double expiry, double strike);
    double payoff(double z) const override;
    optionType GetOptionType() const override;
};
