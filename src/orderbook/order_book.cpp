#include "orderbook/order_book.hpp"

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace trading {

std::vector<Trade> OrderBook::add_order(const OrderId& id, Side side, double price, Quantity qty) {
    if (qty <= 0) {
        throw std::invalid_argument("quantity must be positive");
    }
    if (price <= 0.0) {
        throw std::invalid_argument("price must be positive");
    }
    if (order_index_.find(id) != order_index_.end()) {
        throw std::invalid_argument("duplicate order id: " + id);
    }

    Order incoming{id, side, price, qty, next_seq_++};
    return match_incoming(incoming);
}

bool OrderBook::cancel_order(const OrderId& id) {
    auto idx_it = order_index_.find(id);
    if (idx_it == order_index_.end()) {
        return false;
    }

    const OrderRef ref = idx_it->second;
    if (ref.side == Side::Buy) {
        auto level_it = buys_.find(ref.price);
        if (level_it != buys_.end()) {
            level_it->second.erase(ref.it);
            if (level_it->second.empty()) {
                buys_.erase(level_it);
            }
        }
    } else {
        auto level_it = sells_.find(ref.price);
        if (level_it != sells_.end()) {
            level_it->second.erase(ref.it);
            if (level_it->second.empty()) {
                sells_.erase(level_it);
            }
        }
    }

    order_index_.erase(idx_it);
    return true;
}

bool OrderBook::modify_order(const OrderId& id, double new_price, Quantity new_qty) {
    auto idx_it = order_index_.find(id);
    if (idx_it == order_index_.end()) {
        return false;
    }

    if (new_qty <= 0 || new_price <= 0.0) {
        throw std::invalid_argument("modified values must be positive");
    }

    const Side side = idx_it->second.side;
    cancel_order(id);
    (void)add_order(id, side, new_price, new_qty);
    return true;
}

std::string OrderBook::print_book() const {
    std::ostringstream out;
    out << "=== ORDER BOOK ===\n";
    out << "SELL (price asc):\n";
    for (const auto& [price, queue] : sells_) {
        Quantity level_qty = 0;
        for (const auto& node : queue) {
            level_qty += node.data.qty;
        }
        out << std::fixed << std::setprecision(2) << price << " -> " << level_qty << "\n";
    }

    out << "BUY (price desc):\n";
    for (const auto& [price, queue] : buys_) {
        Quantity level_qty = 0;
        for (const auto& node : queue) {
            level_qty += node.data.qty;
        }
        out << std::fixed << std::setprecision(2) << price << " -> " << level_qty << "\n";
    }
    return out.str();
}

std::vector<Trade> OrderBook::match_incoming(Order incoming) {
    std::vector<Trade> trades;

    if (incoming.side == Side::Buy) {
        while (incoming.qty > 0 && !sells_.empty()) {
            auto best_sell_it = sells_.begin();
            const double resting_price = best_sell_it->first;
            if (!is_crossing(incoming.side, incoming.price, resting_price)) {
                break;
            }

            auto& queue = best_sell_it->second;
            auto resting_it = queue.begin();
            Order& resting = resting_it->data;

            const Quantity fill_qty = std::min(incoming.qty, resting.qty);
            trades.push_back(Trade{incoming.id, resting.id, resting.price, fill_qty, next_seq_++});

            incoming.qty -= fill_qty;
            resting.qty -= fill_qty;

            if (resting.qty == 0) {
                order_index_.erase(resting.id);
                queue.erase(resting_it);
                if (queue.empty()) {
                    sells_.erase(best_sell_it);
                }
            }
        }
    } else {
        while (incoming.qty > 0 && !buys_.empty()) {
            auto best_buy_it = buys_.begin();
            const double resting_price = best_buy_it->first;
            if (!is_crossing(incoming.side, incoming.price, resting_price)) {
                break;
            }

            auto& queue = best_buy_it->second;
            auto resting_it = queue.begin();
            Order& resting = resting_it->data;

            const Quantity fill_qty = std::min(incoming.qty, resting.qty);
            trades.push_back(Trade{resting.id, incoming.id, resting.price, fill_qty, next_seq_++});

            incoming.qty -= fill_qty;
            resting.qty -= fill_qty;

            if (resting.qty == 0) {
                order_index_.erase(resting.id);
                queue.erase(resting_it);
                if (queue.empty()) {
                    buys_.erase(best_buy_it);
                }
            }
        }
    }

    if (incoming.qty > 0) {
        add_resting(std::move(incoming));
    }

    return trades;
}

void OrderBook::add_resting(Order&& order) {
    const double price = order.price;
    const OrderId id = order.id;

    if (order.side == Side::Buy) {
        auto& queue = buys_[price];
        queue.push_back(OrderNode{std::move(order)});
        auto it = queue.end();
        --it;
        order_index_[id] = OrderRef{Side::Buy, price, it};
        return;
    }

    auto& queue = sells_[price];
    queue.push_back(OrderNode{std::move(order)});
    auto it = queue.end();
    --it;
    order_index_[id] = OrderRef{Side::Sell, price, it};
}

bool OrderBook::is_crossing(Side incoming_side, double incoming_price, double resting_price) const {
    if (incoming_side == Side::Buy) {
        return incoming_price >= resting_price;
    }
    return incoming_price <= resting_price;
}

}  // namespace trading
