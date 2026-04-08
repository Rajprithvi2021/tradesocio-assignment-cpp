#pragma once

#include <string>
#include <vector>

#include "orderbook/order_book.hpp"
#include "orderbook/trade.hpp"

namespace trading {

class MatchingEngine {
public:
    std::vector<Trade> on_new(const OrderId& id, Side side, double price, Quantity qty);
    bool on_cancel(const OrderId& id);
    bool on_modify(const OrderId& id, double new_price, Quantity new_qty);
    std::string on_print() const;

private:
    OrderBook book_;
};

}  // namespace trading
