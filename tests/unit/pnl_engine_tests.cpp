#include <iostream>
#include <stdexcept>

#include "common/side.hpp"
#include "pnl/pnl_engine.hpp"
#include "test_utils.hpp"

using trading::PnlEngine;
using trading::Side;

int run_pnl_engine_tests() {
    int failures = 0;

    try {
        PnlEngine pnl;
        pnl.on_fill("AAPL", Side::Buy, 10, 100.0);
        pnl.on_fill("AAPL", Side::Buy, 10, 110.0);
        pnl.on_fill("AAPL", Side::Sell, 5, 120.0);
        pnl.on_price("AAPL", 115.0);

        const auto* pos = pnl.get_position("AAPL");
        test::require(pos != nullptr, "position should exist");
        test::require(pos->net_qty == 15, "net qty mismatch");
        test::require_close(pos->avg_price, 105.0, 1e-9, "avg price mismatch");
        test::require_close(pos->realized_pnl, 75.0, 1e-9, "realized pnl mismatch");
        test::require_close(pos->unrealized_pnl(), 150.0, 1e-9, "unrealized pnl mismatch");
        std::cout << "[PASS] basic pnl lifecycle\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] basic pnl lifecycle: " << ex.what() << "\n";
    }

    try {
        PnlEngine pnl;
        pnl.on_fill("MSFT", Side::Buy, 15, 105.0);
        pnl.on_fill("MSFT", Side::Sell, 20, 90.0);
        const auto* pos = pnl.get_position("MSFT");
        test::require(pos != nullptr, "position should exist after flip");
        test::require(pos->net_qty == -5, "net qty should flip short");
        test::require_close(pos->avg_price, 90.0, 1e-9, "avg should reset to flip price");
        test::require_close(pos->realized_pnl, -225.0, 1e-9, "realized mismatch for flip");
        std::cout << "[PASS] flip position pnl\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] flip position pnl: " << ex.what() << "\n";
    }

    try {
        PnlEngine pnl;
        pnl.on_fill("TSLA", Side::Buy, 10, 50.0);
        pnl.on_fill("TSLA", Side::Sell, 10, 55.0);
        const auto* pos = pnl.get_position("TSLA");
        test::require(pos != nullptr, "position should exist");
        test::require(pos->net_qty == 0, "position should be flat");
        test::require_close(pos->avg_price, 0.0, 1e-9, "avg should reset when flat");
        test::require_close(pos->realized_pnl, 50.0, 1e-9, "realized pnl for full close mismatch");
        std::cout << "[PASS] full close behavior\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] full close behavior: " << ex.what() << "\n";
    }

    try {
        PnlEngine pnl;
        pnl.on_fill("NVDA", Side::Sell, 8, 200.0);
        pnl.on_price("NVDA", 190.0);
        const auto* pos = pnl.get_position("NVDA");
        test::require(pos != nullptr, "short position should exist");
        test::require(pos->net_qty == -8, "short net qty mismatch");
        test::require_close(pos->unrealized_pnl(), 80.0, 1e-9, "short unrealized pnl mismatch");
        std::cout << "[PASS] short unrealized pnl\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] short unrealized pnl: " << ex.what() << "\n";
    }

    try {
        PnlEngine pnl;
        pnl.on_price("META", 99.0);
        const auto* pos = pnl.get_position("META");
        test::require(pos != nullptr, "price update should create symbol state");
        test::require(pos->net_qty == 0, "net qty should remain flat");
        test::require_close(pos->avg_price, 0.0, 1e-9, "avg price should be zero for empty position");
        test::require_close(pos->unrealized_pnl(), 0.0, 1e-9, "unrealized should be zero when flat");
        std::cout << "[PASS] price-only symbol state\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] price-only symbol state: " << ex.what() << "\n";
    }

    try {
        PnlEngine pnl;
        bool threw_fill_qty = false;
        bool threw_fill_price = false;
        bool threw_mark = false;

        try {
            pnl.on_fill("ERR1", Side::Buy, 0, 10.0);
        } catch (const std::invalid_argument&) {
            threw_fill_qty = true;
        }

        try {
            pnl.on_fill("ERR2", Side::Buy, 1, 0.0);
        } catch (const std::invalid_argument&) {
            threw_fill_price = true;
        }

        try {
            pnl.on_price("ERR3", 0.0);
        } catch (const std::invalid_argument&) {
            threw_mark = true;
        }

        test::require(threw_fill_qty && threw_fill_price && threw_mark, "invalid inputs should throw");
        std::cout << "[PASS] invalid pnl input validation\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] invalid pnl input validation: " << ex.what() << "\n";
    }

    return failures;
}
