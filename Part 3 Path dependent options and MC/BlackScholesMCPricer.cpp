#include "BlackScholesMCPricer.h"
#include "AsianOption.h"
#include "MT.h"
#include <cmath>
#include <stdexcept>

BlackScholesMCPricer::BlackScholesMCPricer(Option* option, double initial_price,
                                           double interest_rate, double volatility)
    : _option(option), _S0(initial_price), _r(interest_rate), _sigma(volatility),
      _nbPaths(0), _mean(0.0), _m2(0.0) {
    if (!option) throw std::invalid_argument("BlackScholesMCPricer: null option");
    if (option->isAmericanOption())
        throw std::invalid_argument("BlackScholesMCPricer: American options are not supported");
    if (initial_price <= 0.0 || volatility < 0.0)
        throw std::invalid_argument("BlackScholesMCPricer: invalid parameters");
}

int BlackScholesMCPricer::getNbPaths() const { return _nbPaths; }

void BlackScholesMCPricer::generate(int nb_paths) {
    if (nb_paths < 0) throw std::invalid_argument("generate: nb_paths must be nonnegative");

    std::vector<double> times;
    if (const AsianOption* a = dynamic_cast<const AsianOption*>(_option))
        times = a->getTimeSteps();
    else
        times.push_back(_option->getExpiry());

    const double drift = _r - 0.5 * _sigma * _sigma;
    std::vector<double> path(times.size());   // tampon local, non conserve dans l'objet

    for (int p = 0; p < nb_paths; ++p) {
        double S = _S0, tPrev = 0.0;
        for (size_t k = 0; k < times.size(); ++k) {
            double dt = times[k] - tPrev;
            S *= std::exp(drift * dt + _sigma * std::sqrt(dt) * MT::rand_norm());
            path[k] = S;
            tPrev = times[k];
        }
        double x = _option->payoffPath(path);

        // mise a jour incrementale (Welford)
        ++_nbPaths;
        double delta = x - _mean;
        _mean += delta / _nbPaths;
        _m2 += delta * (x - _mean);
    }
}

double BlackScholesMCPricer::operator()() const {
    if (_nbPaths == 0)
        throw std::logic_error("BlackScholesMCPricer: no path generated yet");
    return std::exp(-_r * _option->getExpiry()) * _mean;
}

std::vector<double> BlackScholesMCPricer::confidenceInterval() const {
    if (_nbPaths < 2)
        throw std::logic_error("BlackScholesMCPricer: need at least 2 paths for a confidence interval");
    double df = std::exp(-_r * _option->getExpiry());
    double se = std::sqrt(_m2 / (_nbPaths - 1) / _nbPaths);
    double price = df * _mean;
    return {price - 1.96 * df * se, price + 1.96 * df * se};
}
