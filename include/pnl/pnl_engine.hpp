#pragma once

#include <string>
#include <unordered_map>

#include "common/side.hpp"
#include "pnl/position.hpp"

namespace trading {

class PnlEngine {
public:
    void on_fill(const Symbol& symbol, Side side, Quantity qty, double price);
    void on_price(const Symbol& symbol, double mark_price);
    std::string print_positions() const;

    const Position* get_position(const Symbol& symbol) const;

private:
    static int sign(Quantity value);

    std::unordered_map<Symbol, Position> positions_;
};

}  // namespace trading
