#include <iostream>
#include <stdexcept>

#include "common/side.hpp"
#include "orderbook/matching_engine.hpp"
#include "pnl/pnl_engine.hpp"
#include "test_utils.hpp"

using trading::MatchingEngine;
using trading::PnlEngine;
using trading::Side;

int run_end_to_end_tests() {
    int failures = 0;

    try {
        MatchingEngine matcher;
        PnlEngine pnl;

        (void)matcher.on_new("s1", Side::Sell, 100.0, 10);
        auto trades = matcher.on_new("b1", Side::Buy, 101.0, 6);
        test::require(trades.size() == 1, "expected one trade");
        test::require(trades[0].qty == 6, "trade qty should be 6");

        pnl.on_fill("BTCUSD", Side::Buy, 6, trades[0].price);
        pnl.on_price("BTCUSD", 103.0);

        const auto* pos = pnl.get_position("BTCUSD");
        test::require(pos != nullptr, "position should exist");
        test::require(pos->net_qty == 6, "net qty mismatch");
        test::require_close(pos->unrealized_pnl(), 18.0, 1e-9, "unrealized pnl mismatch");
        std::cout << "[PASS] end to end matching + pnl\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] end to end matching + pnl: " << ex.what() << "\n";
    }

    try {
        MatchingEngine matcher;
        PnlEngine pnl;

        (void)matcher.on_new("s1", Side::Sell, 100.0, 5);
        auto t1 = matcher.on_new("b1", Side::Buy, 101.0, 5);
        test::require(t1.size() == 1, "first trade expected");
        pnl.on_fill("ETHUSD", Side::Buy, t1[0].qty, t1[0].price);

        auto t2 = matcher.on_new("s2", Side::Sell, 99.0, 5);
        test::require(t2.empty(), "second sell should rest with no bid");
        auto t3 = matcher.on_new("b2", Side::Buy, 100.0, 5);
        test::require(t3.size() == 1, "second match expected");
        pnl.on_fill("ETHUSD", Side::Sell, t3[0].qty, t3[0].price);

        const auto* pos = pnl.get_position("ETHUSD");
        test::require(pos != nullptr, "position should exist");
        test::require(pos->net_qty == 0, "position should close flat");
        test::require_close(pos->realized_pnl, -5.0, 1e-9, "realized pnl mismatch after round trip");
        std::cout << "[PASS] integrated round-trip position close\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] integrated round-trip position close: " << ex.what() << "\n";
    }

    return failures;
}
