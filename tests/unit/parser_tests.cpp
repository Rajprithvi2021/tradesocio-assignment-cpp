#include <iostream>
#include <stdexcept>

#include "io/parser.hpp"
#include "test_utils.hpp"

int run_parser_tests() {
    int failures = 0;

    try {
        auto empty = trading::parse_line("   \t   ");
        test::require(!empty.has_value(), "empty line should return nullopt");

        auto comment = trading::parse_line("   # this is comment");
        test::require(!comment.has_value(), "comment line should return nullopt");
        std::cout << "[PASS] parser ignores empty/comment lines\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] parser ignores empty/comment lines: " << ex.what() << "\n";
    }

    try {
        auto cmd = trading::parse_line("new ord1 buy 101.5 8");
        test::require(cmd.has_value(), "command should parse");
        test::require(cmd->op == "NEW", "op should be normalized to uppercase");
        test::require(cmd->args.size() == 4, "arg count mismatch");
        test::require(cmd->args[0] == "ord1", "arg 0 mismatch");
        test::require(cmd->args[1] == "buy", "parser should preserve arg case/content");
        std::cout << "[PASS] parser normalization and tokenization\n";
    } catch (const std::exception& ex) {
        failures++;
        std::cerr << "[FAIL] parser normalization and tokenization: " << ex.what() << "\n";
    }

    return failures;
}
