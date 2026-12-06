#pragma once
#include "Option.h"

enum class optionType { call, put };

class EuropeanVanillaOption : public Option {
private:
    double _strike;

public:
    using optionType = ::optionType;

    EuropeanVanillaOption(double expiry, double strike);
    virtual optionType GetOptionType() const = 0;

    friend class BlackScholesPricer;
};
