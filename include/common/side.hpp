#pragma once

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <string>

namespace trading {

enum class Side { Buy, Sell };

inline std::string to_string(Side side) {
    return side == Side::Buy ? "BUY" : "SELL";
}

inline Side parse_side(const std::string& raw) {
    std::string normalized = raw;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });

    if (normalized == "BUY") {
        return Side::Buy;
    }
    if (normalized == "SELL") {
        return Side::Sell;
    }
    throw std::invalid_argument("invalid side: " + raw);
}

}  // namespace trading
