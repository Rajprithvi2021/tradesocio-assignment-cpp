#pragma once

#include <string>
#include <vector>

#include "io/parser.hpp"
#include "orderbook/matching_engine.hpp"
#include "pnl/pnl_engine.hpp"

namespace trading {

class TradingService {
public:
    std::vector<std::string> execute(const ParsedCommand& cmd);

private:
    std::vector<std::string> handle_print(const std::vector<std::string>& args) const;

    MatchingEngine matcher_;
    PnlEngine pnl_;
};

}  // namespace trading
