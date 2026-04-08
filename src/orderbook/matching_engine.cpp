#include "orderbook/matching_engine.hpp"

namespace trading {

std::vector<Trade> MatchingEngine::on_new(const OrderId& id, Side side, double price, Quantity qty) {
    return book_.add_order(id, side, price, qty);
}

bool MatchingEngine::on_cancel(const OrderId& id) {
    return book_.cancel_order(id);
}

bool MatchingEngine::on_modify(const OrderId& id, double new_price, Quantity new_qty) {
    return book_.modify_order(id, new_price, new_qty);
}

std::string MatchingEngine::on_print() const {
    return book_.print_book();
}

}  // namespace trading
