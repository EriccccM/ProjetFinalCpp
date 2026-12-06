#pragma once
#include "EuropeanDigitalOption.h"

class EuropeanDigitalPutOption : public EuropeanDigitalOption {
private:
    double _k;

public:
    EuropeanDigitalPutOption(double expiry, double strike);
    double payoff(double z) const override;
    optionType GetOptionType() const override;
};
