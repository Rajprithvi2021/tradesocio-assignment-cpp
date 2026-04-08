#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "app/trading_service.hpp"
#include "concurrency/async_processor.hpp"
#include "io/parser.hpp"

int main(int argc, char* argv[]) {
    trading::TradingService service;
    trading::AsyncProcessor async;
    const bool async_mode = (argc > 1 && std::string(argv[1]) == "--async");
    if (async_mode) {
        async.start();
    }

    std::cout << "Tradesocio Take-Home CLI\n";
    std::cout << "Commands: NEW CANCEL MODIFY PRINT [BOOK|PNL|ALL] FILL PRICE EXIT\n";
    std::cout << "Aliases: PRINT_BOOK PRINT_PNL\n";
    std::cout << "Mode: " << (async_mode ? "ASYNC (producer-consumer)" : "SYNC") << "\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        auto parsed = trading::parse_line(line);
        if (!parsed.has_value()) {
            continue;
        }

        try {
            if (parsed->op == "EXIT") {
                break;
            }

            std::vector<std::string> output;
            if (async_mode) {
                async.submit(*parsed);
                async.wait_until_drained();
                output = async.consume_output();
            } else {
                output = service.execute(*parsed);
            }

            for (const auto& line : output) {
                if (line != "EXIT") {
                    std::cout << line << "\n";
                }
            }
        } catch (const std::exception& ex) {
            std::cout << "ERROR: " << ex.what() << "\n";
        }
    }

    if (async_mode) {
        async.stop();
    }

    return 0;
}
