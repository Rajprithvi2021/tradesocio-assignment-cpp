#pragma once

#include <optional>
#include <string>
#include <vector>

namespace trading {

struct ParsedCommand {
    std::string op;
    std::vector<std::string> args;
};

std::optional<ParsedCommand> parse_line(const std::string& line);

}  // namespace trading
