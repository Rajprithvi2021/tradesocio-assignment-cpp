#include <exception>
#include <iostream>

int run_order_book_tests();
int run_pnl_engine_tests();
int run_trading_service_tests();
int run_async_processor_tests();
int run_parser_tests();
int run_side_tests();
int run_end_to_end_tests();

int main() {
    int failures = 0;

    try {
        failures += run_order_book_tests();
    } catch (const std::exception& ex) {
        std::cerr << "order_book_tests crashed: " << ex.what() << "\n";
        failures++;
    }

    try {
        failures += run_pnl_engine_tests();
    } catch (const std::exception& ex) {
        std::cerr << "pnl_engine_tests crashed: " << ex.what() << "\n";
        failures++;
    }

    try {
        failures += run_trading_service_tests();
    } catch (const std::exception& ex) {
        std::cerr << "trading_service_tests crashed: " << ex.what() << "\n";
        failures++;
    }

    try {
        failures += run_async_processor_tests();
    } catch (const std::exception& ex) {
        std::cerr << "async_processor_tests crashed: " << ex.what() << "\n";
        failures++;
    }

    try {
        failures += run_parser_tests();
    } catch (const std::exception& ex) {
        std::cerr << "parser_tests crashed: " << ex.what() << "\n";
        failures++;
    }

    try {
        failures += run_side_tests();
    } catch (const std::exception& ex) {
        std::cerr << "side_tests crashed: " << ex.what() << "\n";
        failures++;
    }

    try {
        failures += run_end_to_end_tests();
    } catch (const std::exception& ex) {
        std::cerr << "integration_tests crashed: " << ex.what() << "\n";
        failures++;
    }

    if (failures == 0) {
        std::cout << "ALL TESTS PASSED\n";
        return 0;
    }

    std::cerr << "TEST FAILURES: " << failures << "\n";
    return 1;
}
