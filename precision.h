#pragma once
#include <cmath>
constexpr double EPS = 1e-9; // ~2.22e-16 for double
inline bool isZero(double x){ return std::abs(x) < EPS;}