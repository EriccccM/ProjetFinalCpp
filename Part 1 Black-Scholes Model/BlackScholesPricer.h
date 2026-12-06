#pragma once
#include "Option.h"
#include "EuropeanVanillaOption.h"
#include "EuropeanDigitalOption.h"

class BlackScholesPricer {
private:
    Option* _option;
    double _S;
    double _r;
    double _sigma;
    double _strike;
    optionType _type;
    bool _digital;

public:
    BlackScholesPricer(EuropeanVanillaOption* option, double asset_price,
                       double interest_rate, double volatility);
    BlackScholesPricer(EuropeanDigitalOption* option, double asset_price,
                       double interest_rate, double volatility);

    double operator()() const;
    double delta() const;
};
