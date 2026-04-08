#pragma once

#include "common/types.hpp"

namespace trading {

struct Trade {
    OrderId buy_order_id;
    OrderId sell_order_id;
    double price{};
    Quantity qty{};
    Sequence seq{};
};

}  // namespace trading
