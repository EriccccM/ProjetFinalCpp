#include "CRRPricer.h"
#include <cmath>
#include <stdexcept>

namespace {
void checkBS(Option* option, int depth, double sigma) {
    if (!option) throw std::invalid_argument("CRRPricer: null option");
    if (depth <= 0) throw std::invalid_argument("CRRPricer: depth must be positive");
    if (sigma <= 0.0) throw std::invalid_argument("CRRPricer: volatility must be positive");
}
double bsStep(Option* option, int depth) { return option->getExpiry() / depth; }

double bsUp(Option* o, int N, double r, double sigma) {
    checkBS(o, N, sigma);
    double h = bsStep(o, N);
    return std::exp((r + 0.5 * sigma * sigma) * h + sigma * std::sqrt(h)) - 1.0;
}
double bsDown(Option* o, int N, double r, double sigma) {
    checkBS(o, N, sigma);
    double h = bsStep(o, N);
    return std::exp((r + 0.5 * sigma * sigma) * h - sigma * std::sqrt(h)) - 1.0;
}
double bsRate(Option* o, int N, double r, double sigma) {
    checkBS(o, N, sigma);
    return std::exp(r * bsStep(o, N)) - 1.0;
}
}

CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
                     double up, double down, double interest_rate)
    : _option(option), _depth(depth), _S0(asset_price), _U(up), _D(down), _R(interest_rate),
      _computed(false) {
    if (!option) throw std::invalid_argument("CRRPricer: null option");
    if (option->isAsianOption())
        throw std::invalid_argument("CRRPricer: Asian options are not supported");
    if (depth < 0) throw std::invalid_argument("CRRPricer: depth must be nonnegative");
    if (asset_price <= 0.0) throw std::invalid_argument("CRRPricer: S0 must be positive");
    if (!(up > down && down > -1.0))
        throw std::invalid_argument("CRRPricer: need U > D > -1");
    if (!(down < interest_rate && interest_rate < up))
        throw std::invalid_argument("CRRPricer: arbitrage opportunity (need D < R < U)");

    _tree.setDepth(depth);
    _exercise.setDepth(depth);
}

CRRPricer::CRRPricer(Option* option, int depth, double asset_price,
                     double r, double volatility)
    : CRRPricer(option, depth, asset_price,
                bsUp(option, depth, r, volatility),
                bsDown(option, depth, r, volatility),
                bsRate(option, depth, r, volatility)) {}

void CRRPricer::compute() {
    const double q = (_R - _D) / (_U - _D);
    const bool american = _option->isAmericanOption();
    const int N = _depth;

    for (int i = 0; i <= N; ++i) {
        double S = _S0 * std::pow(1.0 + _U, i) * std::pow(1.0 + _D, N - i);
        _tree.setNode(N, i, _option->payoff(S));
        _exercise.setNode(N, i, american);
    }
    for (int n = N - 1; n >= 0; --n) {
        for (int i = 0; i <= n; ++i) {
            double cont = (q * _tree.getNode(n + 1, i + 1) + (1.0 - q) * _tree.getNode(n + 1, i))
                          / (1.0 + _R);
            if (american) {
                double S = _S0 * std::pow(1.0 + _U, i) * std::pow(1.0 + _D, n - i);
                double intrinsic = _option->payoff(S);
                bool ex = intrinsic >= cont;
                _exercise.setNode(n, i, ex);
                _tree.setNode(n, i, ex ? intrinsic : cont);
            } else {
                _tree.setNode(n, i, cont);
            }
        }
    }
    _computed = true;
}

double CRRPricer::get(int n, int i) {
    if (!_computed) compute();
    return _tree.getNode(n, i);
}

bool CRRPricer::getExercise(int n, int i) {
    if (!_computed) compute();
    return _exercise.getNode(n, i);
}

double CRRPricer::operator()(bool closed_form) {
    // La formule fermee n'est valable que pour les options europeennes :
    // pour une option americaine on utilise la procedure CRR.
    if (closed_form && !_option->isAmericanOption()) {
        const double q = (_R - _D) / (_U - _D);
        const int N = _depth;
        double sum = 0.0;
        for (int i = 0; i <= N; ++i) {
            double logBinom = std::lgamma(N + 1.0) - std::lgamma(i + 1.0) - std::lgamma(N - i + 1.0);
            double w = std::exp(logBinom + i * std::log(q) + (N - i) * std::log(1.0 - q));
            double S = _S0 * std::pow(1.0 + _U, i) * std::pow(1.0 + _D, N - i);
            sum += w * _option->payoff(S);
        }
        return sum / std::pow(1.0 + _R, N);
    }
    if (!_computed) compute();
    return _tree.getNode(0, 0);
}
