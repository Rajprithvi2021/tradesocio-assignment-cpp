#pragma once

#include <condition_variable>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <vector>

#include "app/trading_service.hpp"
#include "io/parser.hpp"

namespace trading {

class AsyncProcessor {
public:
    AsyncProcessor() = default;
    ~AsyncProcessor();

    AsyncProcessor(const AsyncProcessor&) = delete;
    AsyncProcessor& operator=(const AsyncProcessor&) = delete;

    void start();
    void stop();
    void submit(const ParsedCommand& cmd);
    void wait_until_drained();

    std::vector<std::string> consume_output();

private:
    void run();

    TradingService service_;
    std::queue<ParsedCommand> queue_;
    std::vector<std::string> output_buffer_;

    std::mutex mu_;
    std::condition_variable cv_;
    std::condition_variable drained_cv_;

    bool running_{false};
    bool stop_requested_{false};
    bool worker_busy_{false};
    std::thread worker_;
};

}  // namespace trading
