#include <iostream>
#include <stdexcept>

#include "app/trading_service.hpp"
#include "io/parser.hpp"
#include "test_utils.hpp"

int run_trading_service_tests() {
    int failures = 0;

    try {
        trading::TradingService service;

        auto cmd1 = trading::parse_line("NEW s1 SELL 100 10");
        auto cmd2 = trading::parse_line("NEW b1 BUY 101 4");
        auto cmd3 = trading::parse_line("PRINT BOOK");

        test::require(cmd1.has_value() && cmd2.has_value() && cmd3.has_value(), "parser should parse commands");
        (void)service.execute(*cmd1);
        const auto out2 = service.execute(*cmd2);
        test::require(!out2.empty(), "trade output expected");
        test::require(out2[0].find("TRADE") != std::string::npos, "trade line missing");
        test::require(out2[0].find("px=100.00") != std::string::npos, "trade price format should be fixed to 2 decimals");

        const auto book = service.execute(*cmd3);
        test::require(book.size() == 1, "PRINT BOOK should return one block");
        test::require(book[0].find("100.00 -> 6") != std::string::npos, "remaining qty should be 6");
        std::cout << "[PASS] service routes core order-book commands\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] service routes core order-book commands: " << ex.what() << "\n";
    }

    try {
        trading::TradingService service;
        auto fill = trading::parse_line("FILL AAPL BUY 10 100");
        auto price = trading::parse_line("PRICE AAPL 105");
        auto print_alias = trading::parse_line("PRINT_PNL");
        auto print_main = trading::parse_line("PRINT PNL");
        auto print_all = trading::parse_line("PRINT");

        test::require(fill.has_value() && price.has_value() && print_alias.has_value() &&
                          print_main.has_value() && print_all.has_value(),
                      "parser parse failure");
        (void)service.execute(*fill);
        (void)service.execute(*price);

        const auto alias_out = service.execute(*print_alias);
        const auto main_out = service.execute(*print_main);
        const auto all_out = service.execute(*print_all);
        test::require(alias_out.size() == 1 && main_out.size() == 1, "print pnl should return one block");
        test::require(alias_out[0] == main_out[0], "PRINT alias and PRINT PNL should match");
        test::require(all_out.size() == 2, "PRINT should return both BOOK and PNL blocks");
        std::cout << "[PASS] PRINT compatibility and aliases\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] PRINT compatibility and aliases: " << ex.what() << "\n";
    }

    try {
        trading::TradingService service;
        auto lower_new_1 = trading::parse_line("new s9 sell 200 5");
        auto lower_new_2 = trading::parse_line("new b9 buy 201 2");
        auto lower_print = trading::parse_line("print book");

        test::require(lower_new_1.has_value() && lower_new_2.has_value() && lower_print.has_value(),
                      "lowercase command parse failure");
        (void)service.execute(*lower_new_1);
        const auto out = service.execute(*lower_new_2);
        test::require(!out.empty(), "expected trade output for lowercase commands");
        const auto print_out = service.execute(*lower_print);
        test::require(print_out.size() == 1, "lowercase print should return one block");
        test::require(print_out[0].find("200.00 -> 3") != std::string::npos, "remaining qty mismatch in lowercase flow");
        std::cout << "[PASS] case-insensitive commands and side parsing\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] case-insensitive commands and side parsing: " << ex.what() << "\n";
    }

    try {
        trading::TradingService service;
        bool threw_unknown = false;
        auto unknown = trading::parse_line("BOGUS");
        test::require(unknown.has_value(), "unknown command should still parse");
        try {
            (void)service.execute(*unknown);
        } catch (const std::invalid_argument&) {
            threw_unknown = true;
        }
        test::require(threw_unknown, "unknown command should throw");
        std::cout << "[PASS] unknown command validation\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] unknown command validation: " << ex.what() << "\n";
    }

    try {
        trading::TradingService service;
        auto bad_new = trading::parse_line("NEW only_two_args BUY");
        auto bad_print = trading::parse_line("PRINT BOOK EXTRA");
        test::require(bad_new.has_value() && bad_print.has_value(), "parse failure for invalid syntax lines");

        bool threw_bad_new = false;
        bool threw_bad_print = false;
        try {
            (void)service.execute(*bad_new);
        } catch (const std::invalid_argument&) {
            threw_bad_new = true;
        }
        try {
            (void)service.execute(*bad_print);
        } catch (const std::invalid_argument&) {
            threw_bad_print = true;
        }

        test::require(threw_bad_new && threw_bad_print, "invalid syntax should throw");
        std::cout << "[PASS] syntax validation errors\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] syntax validation errors: " << ex.what() << "\n";
    }

    try {
        trading::TradingService service;
        auto print_invalid = trading::parse_line("PRINT BLAH");
        test::require(print_invalid.has_value(), "parse failure for invalid print");
        bool threw = false;
        try {
            (void)service.execute(*print_invalid);
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        test::require(threw, "invalid print target must throw");
        std::cout << "[PASS] print target validation\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] print target validation: " << ex.what() << "\n";
    }

    return failures;
}
