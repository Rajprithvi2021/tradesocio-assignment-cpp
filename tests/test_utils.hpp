#pragma once

#include <cmath>
#include <stdexcept>
#include <string>

namespace test {

inline void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

inline void require_close(double actual, double expected, double eps, const std::string& message) {
    if (std::fabs(actual - expected) > eps) {
        throw std::runtime_error(message + " actual=" + std::to_string(actual) + " expected=" + std::to_string(expected));
    }
}

}  // namespace test
