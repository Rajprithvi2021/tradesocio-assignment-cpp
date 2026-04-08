#include <iostream>
#include <stdexcept>

#include "concurrency/async_processor.hpp"
#include "io/parser.hpp"
#include "test_utils.hpp"

int run_async_processor_tests() {
    int failures = 0;

    try {
        trading::AsyncProcessor processor;
        auto cmd = trading::parse_line("PRINT");
        test::require(cmd.has_value(), "parse failure");

        bool threw = false;
        try {
            processor.submit(*cmd);
        } catch (const std::runtime_error&) {
            threw = true;
        }
        test::require(threw, "submit before start should throw");
        std::cout << "[PASS] submit before start validation\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] submit before start validation: " << ex.what() << "\n";
    }

    try {
        trading::AsyncProcessor processor;
        processor.start();

        auto c1 = trading::parse_line("NEW s1 SELL 100 10");
        auto c2 = trading::parse_line("NEW b1 BUY 101 3");
        auto c3 = trading::parse_line("PRINT BOOK");

        test::require(c1.has_value() && c2.has_value() && c3.has_value(), "parse failure");

        processor.submit(*c1);
        processor.submit(*c2);
        processor.submit(*c3);
        processor.wait_until_drained();

        const auto out = processor.consume_output();
        test::require(!out.empty(), "async output should not be empty");

        bool has_trade = false;
        bool has_book = false;
        for (const auto& line : out) {
            if (line.find("TRADE") != std::string::npos) {
                has_trade = true;
            }
            if (line.find("=== ORDER BOOK ===") != std::string::npos) {
                has_book = true;
            }
        }

        test::require(has_trade, "async flow should include trade output");
        test::require(has_book, "async flow should include book snapshot");

        processor.stop();
        std::cout << "[PASS] producer-consumer async processing\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] producer-consumer async processing: " << ex.what() << "\n";
    }

    try {
        trading::AsyncProcessor processor;
        processor.start();

        auto bad_cmd = trading::parse_line("NEW only_two_args");
        test::require(bad_cmd.has_value(), "bad command line should parse");
        processor.submit(*bad_cmd);
        processor.wait_until_drained();
        const auto out = processor.consume_output();
        processor.stop();

        test::require(!out.empty(), "should surface async error");
        test::require(out[0].find("ERROR:") != std::string::npos, "error output should be prefixed");
        std::cout << "[PASS] async error propagation\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] async error propagation: " << ex.what() << "\n";
    }

    try {
        trading::AsyncProcessor processor;
        processor.start();
        auto cmd = trading::parse_line("PRINT");
        test::require(cmd.has_value(), "parse failure");
        processor.submit(*cmd);
        processor.wait_until_drained();

        const auto first = processor.consume_output();
        const auto second = processor.consume_output();
        processor.stop();

        test::require(!first.empty(), "first consume should include output");
        test::require(second.empty(), "second consume should be empty after drain");
        std::cout << "[PASS] async consume output semantics\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] async consume output semantics: " << ex.what() << "\n";
    }

    return failures;
}
