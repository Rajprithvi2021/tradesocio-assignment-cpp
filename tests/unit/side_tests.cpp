#include <iostream>
#include <stdexcept>

#include "common/side.hpp"
#include "test_utils.hpp"

int run_side_tests() {
    int failures = 0;

    try {
        test::require(trading::parse_side("BUY") == trading::Side::Buy, "BUY parse failed");
        test::require(trading::parse_side("sell") == trading::Side::Sell, "lowercase sell parse failed");
        test::require(trading::parse_side("BuY") == trading::Side::Buy, "mixed-case buy parse failed");
        std::cout << "[PASS] side parsing case-insensitive\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] side parsing case-insensitive: " << ex.what() << "\n";
    }

    try {
        bool threw = false;
        try {
            (void)trading::parse_side("HOLD");
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        test::require(threw, "invalid side should throw");
        std::cout << "[PASS] invalid side validation\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] invalid side validation: " << ex.what() << "\n";
    }

    return failures;
}
