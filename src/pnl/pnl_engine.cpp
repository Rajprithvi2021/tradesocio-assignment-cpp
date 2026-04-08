#include "pnl/pnl_engine.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace trading {

void PnlEngine::on_fill(const Symbol& symbol, Side side, Quantity qty, double price) {
    if (qty <= 0 || price <= 0.0) {
        throw std::invalid_argument("FILL requires positive qty and price");
    }

    Position& pos = positions_[symbol];
    pos.symbol = symbol;

    const Quantity signed_fill_qty = (side == Side::Buy) ? qty : -qty;

    if (pos.net_qty == 0 || sign(pos.net_qty) == sign(signed_fill_qty)) {
        const double gross_cost = pos.avg_price * std::abs(static_cast<double>(pos.net_qty)) +
                                  price * std::abs(static_cast<double>(signed_fill_qty));
        pos.net_qty += signed_fill_qty;
        pos.avg_price = gross_cost / std::abs(static_cast<double>(pos.net_qty));
        return;
    }

    const Quantity closing_qty = std::min(std::abs(pos.net_qty), std::abs(signed_fill_qty));
    pos.realized_pnl += static_cast<double>(closing_qty) * (price - pos.avg_price) * sign(pos.net_qty);

    const Quantity old_net = pos.net_qty;
    pos.net_qty += signed_fill_qty;

    if (pos.net_qty == 0) {
        pos.avg_price = 0.0;
        return;
    }

    if (sign(pos.net_qty) != sign(old_net)) {
        pos.avg_price = price;
    }
}

void PnlEngine::on_price(const Symbol& symbol, double mark_price) {
    if (mark_price <= 0.0) {
        throw std::invalid_argument("PRICE must be positive");
    }

    Position& pos = positions_[symbol];
    pos.symbol = symbol;
    pos.mark_price = mark_price;
}

std::string PnlEngine::print_positions() const {
    std::ostringstream out;
    out << "=== POSITIONS ===\n";
    out << "SYMBOL NET_QTY AVG_PRICE REALIZED_PNL UNREALIZED_PNL\n";
    for (const auto& [symbol, pos] : positions_) {
        out << symbol << " "
            << pos.net_qty << " "
            << std::fixed << std::setprecision(2)
            << pos.avg_price << " "
            << pos.realized_pnl << " "
            << pos.unrealized_pnl() << "\n";
    }
    return out.str();
}

const Position* PnlEngine::get_position(const Symbol& symbol) const {
    auto it = positions_.find(symbol);
    if (it == positions_.end()) {
        return nullptr;
    }
    return &it->second;
}

int PnlEngine::sign(Quantity value) {
    if (value > 0) {
        return 1;
    }
    if (value < 0) {
        return -1;
    }
    return 0;
}

}  // namespace trading
