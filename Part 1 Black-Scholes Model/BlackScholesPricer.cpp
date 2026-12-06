#include "BlackScholesPricer.h"
#include <cmath>
#include <stdexcept>

namespace {
double normCdf(double x) { return 0.5 * std::erfc(-x / std::sqrt(2.0)); }
double normPdf(double x) {
    return std::exp(-0.5 * x * x) / std::sqrt(2.0 * 3.14159265358979323846);
}
}

BlackScholesPricer::BlackScholesPricer(EuropeanVanillaOption* option, double asset_price,
                                       double interest_rate, double volatility)
    : _option(option), _S(asset_price), _r(interest_rate), _sigma(volatility),
      _strike(0.0), _type(optionType::call), _digital(false) {
    if (!option) throw std::invalid_argument("BlackScholesPricer: null option");
    _strike = option->_strike;
    _type = option->GetOptionType();
    if (asset_price <= 0.0 || volatility <= 0.0 || _strike <= 0.0 || option->getExpiry() <= 0.0)
        throw std::invalid_argument("BlackScholesPricer: invalid parameters");
}

BlackScholesPricer::BlackScholesPricer(EuropeanDigitalOption* option, double asset_price,
                                       double interest_rate, double volatility)
    : _option(option), _S(asset_price), _r(interest_rate), _sigma(volatility),
      _strike(0.0), _type(optionType::call), _digital(true) {
    if (!option) throw std::invalid_argument("BlackScholesPricer: null option");
    _strike = option->_strike;
    _type = option->GetOptionType();
    if (asset_price <= 0.0 || volatility <= 0.0 || _strike <= 0.0 || option->getExpiry() <= 0.0)
        throw std::invalid_argument("BlackScholesPricer: invalid parameters");
}

double BlackScholesPricer::operator()() const {
    const double T = _option->getExpiry();
    const double sq = _sigma * std::sqrt(T);
    const double d1 = (std::log(_S / _strike) + (_r + 0.5 * _sigma * _sigma) * T) / sq;
    const double d2 = d1 - sq;
    const double df = std::exp(-_r * T);

    if (_digital)
        return _type == optionType::call ? df * normCdf(d2) : df * normCdf(-d2);

    if (_type == optionType::call)
        return _S * normCdf(d1) - _strike * df * normCdf(d2);
    return _strike * df * normCdf(-d2) - _S * normCdf(-d1);
}

double BlackScholesPricer::delta() const {
    const double T = _option->getExpiry();
    const double sq = _sigma * std::sqrt(T);
    const double d1 = (std::log(_S / _strike) + (_r + 0.5 * _sigma * _sigma) * T) / sq;
    const double d2 = d1 - sq;
    const double df = std::exp(-_r * T);

    if (_digital) {
        const double dd = df * normPdf(d2) / (_S * sq);
        return _type == optionType::call ? dd : -dd;
    }
    return _type == optionType::call ? normCdf(d1) : normCdf(d1) - 1.0;
}
