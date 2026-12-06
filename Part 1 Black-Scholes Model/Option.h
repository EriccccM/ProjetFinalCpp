#pragma once
#include <vector>

class Option {
private:
    double _expiry;

public:
    explicit Option(double expiry);
    virtual ~Option() = default;

    double getExpiry() const;

    // Fonction de payoff h
    virtual double payoff(double) const = 0;
    // Payoff dependant du chemin : par defaut h(S_tm)
    virtual double payoffPath(const std::vector<double>&) const;

    virtual bool isAsianOption() const;
    virtual bool isAmericanOption() const;
};
