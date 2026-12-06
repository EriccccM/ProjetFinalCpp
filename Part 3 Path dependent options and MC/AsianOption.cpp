#include "AsianOption.h"
#include <stdexcept>

namespace {
double lastTime(const std::vector<double>& t) {
    if (t.empty())
        throw std::invalid_argument("AsianOption: time steps must not be empty");
    return t.back();
}
}

AsianOption::AsianOption(const std::vector<double>& timeSteps)
    : Option(lastTime(timeSteps)), _timeSteps(timeSteps) {}

const std::vector<double>& AsianOption::getTimeSteps() const { return _timeSteps; }

double AsianOption::payoffPath(const std::vector<double>& path) const {
    if (path.empty())
        throw std::invalid_argument("AsianOption::payoffPath: empty path");
    double sum = 0.0;
    for (double s : path) sum += s;
    return payoff(sum / static_cast<double>(path.size()));
}

bool AsianOption::isAsianOption() const { return true; }
