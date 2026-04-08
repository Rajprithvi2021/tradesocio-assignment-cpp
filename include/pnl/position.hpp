#pragma once

#include "common/types.hpp"

namespace trading {

struct Position {
    Symbol symbol;
    Quantity net_qty{};
    double avg_price{};
    double realized_pnl{};
    double mark_price{};

    double unrealized_pnl() const {
        return static_cast<double>(net_qty) * (mark_price - avg_price);
    }
};

}  // namespace trading
