#include "app/trading_service.hpp"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>

#include "common/side.hpp"

namespace trading {

namespace {

std::string to_upper(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return value;
}

std::string format_trade_line(const Trade& trade) {
    std::ostringstream out;
    out << "TRADE buy=" << trade.buy_order_id << " sell=" << trade.sell_order_id
        << " px=" << std::fixed << std::setprecision(2) << trade.price
        << " qty=" << trade.qty;
    return out.str();
}

}  // namespace

std::vector<std::string> TradingService::execute(const ParsedCommand& cmd) {
    const auto& op = cmd.op;
    const auto& args = cmd.args;

    if (op == "NEW") {
        if (args.size() != 4) {
            throw std::invalid_argument("Usage: NEW <id> <BUY|SELL> <price> <qty>");
        }

        auto trades = matcher_.on_new(args[0], parse_side(args[1]), std::stod(args[2]), std::stoll(args[3]));
        std::vector<std::string> output;
        for (const auto& t : trades) {
            output.push_back(format_trade_line(t));
        }
        if (output.empty()) {
            output.push_back("ACCEPTED");
        }
        return output;
    }

    if (op == "CANCEL") {
        if (args.size() != 1) {
            throw std::invalid_argument("Usage: CANCEL <id>");
        }
        return {matcher_.on_cancel(args[0]) ? "CANCELLED" : "NOT_FOUND"};
    }

    if (op == "MODIFY") {
        if (args.size() != 3) {
            throw std::invalid_argument("Usage: MODIFY <id> <new_price> <new_qty>");
        }
        return {matcher_.on_modify(args[0], std::stod(args[1]), std::stoll(args[2])) ? "MODIFIED" : "NOT_FOUND"};
    }

    if (op == "FILL") {
        if (args.size() != 4) {
            throw std::invalid_argument("Usage: FILL <symbol> <BUY|SELL> <qty> <price>");
        }
        pnl_.on_fill(args[0], parse_side(args[1]), std::stoll(args[2]), std::stod(args[3]));
        return {"FILL_OK"};
    }

    if (op == "PRICE") {
        if (args.size() != 2) {
            throw std::invalid_argument("Usage: PRICE <symbol> <mark_price>");
        }
        pnl_.on_price(args[0], std::stod(args[1]));
        return {"PRICE_OK"};
    }

    if (op == "PRINT" || op == "PRINT_BOOK" || op == "PRINT_PNL") {
        std::vector<std::string> normalized_args = args;
        if (op == "PRINT_BOOK") {
            normalized_args = {"BOOK"};
        } else if (op == "PRINT_PNL") {
            normalized_args = {"PNL"};
        }
        return handle_print(normalized_args);
    }

    if (op == "EXIT") {
        return {"EXIT"};
    }

    throw std::invalid_argument("Unknown command: " + op);
}

std::vector<std::string> TradingService::handle_print(const std::vector<std::string>& args) const {
    if (args.empty()) {
        return {matcher_.on_print(), pnl_.print_positions()};
    }

    if (args.size() != 1) {
        throw std::invalid_argument("Usage: PRINT [BOOK|PNL|ALL]");
    }

    const std::string print_arg = to_upper(args[0]);
    if (print_arg == "ALL") {
        return {matcher_.on_print(), pnl_.print_positions()};
    }
    if (print_arg == "BOOK") {
        return {matcher_.on_print()};
    }
    if (print_arg == "PNL") {
        return {pnl_.print_positions()};
    }

    throw std::invalid_argument("Usage: PRINT [BOOK|PNL|ALL]");
}

}  // namespace trading
