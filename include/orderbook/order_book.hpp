#pragma once

#include <list>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "orderbook/order.hpp"
#include "orderbook/trade.hpp"

namespace trading {

class OrderBook {
public:
    std::vector<Trade> add_order(const OrderId& id, Side side, double price, Quantity qty);
    bool cancel_order(const OrderId& id);
    bool modify_order(const OrderId& id, double new_price, Quantity new_qty);
    std::string print_book() const;

    std::size_t buy_levels() const { return buys_.size(); }
    std::size_t sell_levels() const { return sells_.size(); }

private:
    struct OrderNode {
        Order data;
    };

    struct OrderRef {
        Side side;
        double price;
        std::list<OrderNode>::iterator it;
    };

    using BuyBook = std::map<double, std::list<OrderNode>, std::greater<double>>;
    using SellBook = std::map<double, std::list<OrderNode>, std::less<double>>;

    std::vector<Trade> match_incoming(Order incoming);
    void add_resting(Order&& order);
    bool is_crossing(Side incoming_side, double incoming_price, double resting_price) const;

    BuyBook buys_;
    SellBook sells_;
    std::unordered_map<OrderId, OrderRef> order_index_;
    Sequence next_seq_{1};
};

}  // namespace trading
