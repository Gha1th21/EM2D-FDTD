#ifndef CONSTANTS_HPP
#define CONSTANTS_HPP

#include <cmath>

namespace constants {

constexpr double PI = 3.14159265358979323846;

constexpr double C0 = 299792458.0;

constexpr double MU0 = 4.0 * PI * 1e-7;

constexpr double EPS0 = 1.0 / (MU0 * C0 * C0);

constexpr double ETA0 = std::sqrt(MU0 / EPS0);

}

#endif
