#include <iostream>
#include <stdexcept>

#include "orderbook/order_book.hpp"
#include "test_utils.hpp"

using trading::OrderBook;
using trading::Side;

int run_order_book_tests() {
    int failures = 0;

    try {
        OrderBook book;
        (void)book.add_order("s1", Side::Sell, 100.0, 5);
        (void)book.add_order("s2", Side::Sell, 100.0, 5);

        auto trades = book.add_order("b1", Side::Buy, 101.0, 7);
        test::require(trades.size() == 2, "expected 2 trades");
        test::require(trades[0].sell_order_id == "s1", "price-time priority broken");
        test::require(trades[0].qty == 5, "first fill qty mismatch");
        test::require(trades[1].sell_order_id == "s2", "second fill order mismatch");
        test::require(trades[1].qty == 2, "second fill qty mismatch");

        const std::string snapshot = book.print_book();
        test::require(snapshot.find("100.00 -> 3") != std::string::npos, "remaining qty should be 3");
        std::cout << "[PASS] buy-side price-time priority + partial fills\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] buy-side price-time priority + partial fills: " << ex.what() << "\n";
    }

    try {
        OrderBook book;
        (void)book.add_order("b1", Side::Buy, 100.0, 4);
        (void)book.add_order("b2", Side::Buy, 100.0, 6);

        auto trades = book.add_order("s1", Side::Sell, 99.0, 7);
        test::require(trades.size() == 2, "expected 2 trades for sell aggression");
        test::require(trades[0].buy_order_id == "b1", "sell should hit oldest buy first");
        test::require(trades[0].qty == 4, "first trade qty mismatch");
        test::require(trades[1].buy_order_id == "b2", "second trade buy id mismatch");
        test::require(trades[1].qty == 3, "second trade qty mismatch");
        std::cout << "[PASS] sell-side price-time priority\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] sell-side price-time priority: " << ex.what() << "\n";
    }

    try {
        OrderBook book;
        (void)book.add_order("s1", Side::Sell, 105.0, 5);
        auto trades = book.add_order("b1", Side::Buy, 104.0, 5);
        test::require(trades.empty(), "non-crossing order should not trade");
        const std::string snapshot = book.print_book();
        test::require(snapshot.find("105.00 -> 5") != std::string::npos, "sell level missing");
        test::require(snapshot.find("104.00 -> 5") != std::string::npos, "buy level missing");
        std::cout << "[PASS] non-crossing orders rest in book\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] non-crossing orders rest in book: " << ex.what() << "\n";
    }

    try {
        OrderBook book;
        (void)book.add_order("b2", Side::Buy, 99.0, 10);
        test::require(book.cancel_order("b2"), "cancel should succeed");
        test::require(!book.cancel_order("missing"), "cancel missing should fail");
        std::cout << "[PASS] cancel behavior\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] cancel behavior: " << ex.what() << "\n";
    }

    try {
        OrderBook book;
        (void)book.add_order("b3", Side::Buy, 99.0, 8);
        test::require(book.modify_order("b3", 101.0, 8), "modify should succeed");
        (void)book.add_order("s3", Side::Sell, 101.0, 8);
        const std::string snapshot = book.print_book();
        test::require(snapshot.find("101.00 -> 8") == std::string::npos, "order should be matched after crossing modify");
        std::cout << "[PASS] modify behavior\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] modify behavior: " << ex.what() << "\n";
    }

    try {
        OrderBook book;
        test::require(!book.modify_order("missing", 100.0, 10), "modify missing order should return false");
        std::cout << "[PASS] modify missing order\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] modify missing order: " << ex.what() << "\n";
    }

    try {
        OrderBook book;
        (void)book.add_order("dup", Side::Buy, 100.0, 1);
        bool threw = false;
        try {
            (void)book.add_order("dup", Side::Sell, 99.0, 1);
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        test::require(threw, "duplicate order id should throw");
        std::cout << "[PASS] duplicate order id rejection\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] duplicate order id rejection: " << ex.what() << "\n";
    }

    try {
        OrderBook book;
        bool threw_qty = false;
        bool threw_price = false;
        try {
            (void)book.add_order("bad1", Side::Buy, 100.0, 0);
        } catch (const std::invalid_argument&) {
            threw_qty = true;
        }
        try {
            (void)book.add_order("bad2", Side::Sell, 0.0, 10);
        } catch (const std::invalid_argument&) {
            threw_price = true;
        }
        test::require(threw_qty && threw_price, "invalid qty/price should throw");
        std::cout << "[PASS] invalid order validation\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] invalid order validation: " << ex.what() << "\n";
    }

    try {
        OrderBook book;
        (void)book.add_order("m1", Side::Buy, 100.0, 5);
        bool threw = false;
        try {
            (void)book.modify_order("m1", -1.0, 5);
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        test::require(threw, "invalid modify should throw");
        std::cout << "[PASS] invalid modify validation\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] invalid modify validation: " << ex.what() << "\n";
    }

    try {
        OrderBook book;
        (void)book.add_order("s10", Side::Sell, 101.0, 2);
        (void)book.add_order("s11", Side::Sell, 100.5, 2);
        auto trades = book.add_order("b10", Side::Buy, 101.0, 4);
        test::require(trades.size() == 2, "multi-level match should produce 2 trades");
        test::require_close(trades[0].price, 100.5, 1e-9, "must match best ask first");
        test::require_close(trades[1].price, 101.0, 1e-9, "second fill price mismatch");
        std::cout << "[PASS] best-price matching across levels\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] best-price matching across levels: " << ex.what() << "\n";
    }

    return failures;
}
