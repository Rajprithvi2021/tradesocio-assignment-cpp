#pragma once

#include "common/side.hpp"
#include "common/types.hpp"

namespace trading {

struct Order {
    OrderId id;
    Side side;
    double price{};
    Quantity qty{};
    Sequence seq{};
};

}  // namespace trading
