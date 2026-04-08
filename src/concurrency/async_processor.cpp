#include "concurrency/async_processor.hpp"

#include <stdexcept>

namespace trading {

AsyncProcessor::~AsyncProcessor() {
    stop();
}

void AsyncProcessor::start() {
    std::lock_guard<std::mutex> lock(mu_);
    if (running_) {
        return;
    }

    stop_requested_ = false;
    running_ = true;
    worker_ = std::thread(&AsyncProcessor::run, this);
}

void AsyncProcessor::stop() {
    {
        std::lock_guard<std::mutex> lock(mu_);
        if (!running_) {
            return;
        }
        stop_requested_ = true;
    }
    cv_.notify_all();

    if (worker_.joinable()) {
        worker_.join();
    }

    std::lock_guard<std::mutex> lock(mu_);
    running_ = false;
}

void AsyncProcessor::submit(const ParsedCommand& cmd) {
    {
        std::lock_guard<std::mutex> lock(mu_);
        if (!running_) {
            throw std::runtime_error("AsyncProcessor is not running");
        }
        queue_.push(cmd);
    }
    cv_.notify_one();
}

void AsyncProcessor::wait_until_drained() {
    std::unique_lock<std::mutex> lock(mu_);
    drained_cv_.wait(lock, [&]() { return queue_.empty() && !worker_busy_; });
}

std::vector<std::string> AsyncProcessor::consume_output() {
    std::lock_guard<std::mutex> lock(mu_);
    std::vector<std::string> out;
    out.swap(output_buffer_);
    return out;
}

void AsyncProcessor::run() {
    while (true) {
        ParsedCommand cmd;

        {
            std::unique_lock<std::mutex> lock(mu_);
            cv_.wait(lock, [&]() { return stop_requested_ || !queue_.empty(); });

            if (stop_requested_ && queue_.empty()) {
                worker_busy_ = false;
                drained_cv_.notify_all();
                return;
            }

            worker_busy_ = true;
            cmd = queue_.front();
            queue_.pop();
        }

        std::vector<std::string> result;
        try {
            result = service_.execute(cmd);
        } catch (const std::exception& ex) {
            result = {std::string("ERROR: ") + ex.what()};
        }

        {
            std::lock_guard<std::mutex> lock(mu_);
            for (const auto& line : result) {
                if (line != "EXIT") {
                    output_buffer_.push_back(line);
                }
            }
            worker_busy_ = false;
            if (queue_.empty()) {
                drained_cv_.notify_all();
            }
        }
    }
}

}  // namespace trading
