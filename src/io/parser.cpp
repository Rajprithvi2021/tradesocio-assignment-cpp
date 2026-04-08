#include "io/parser.hpp"

#include <algorithm>
#include <cctype>
#include <sstream>

namespace trading {

namespace {

std::string to_upper(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    return value;
}

}  // namespace

std::optional<ParsedCommand> parse_line(const std::string& line) {
    std::istringstream iss(line);
    std::string op;
    if (!(iss >> op)) {
        return std::nullopt;
    }
    if (!op.empty() && op[0] == '#') {
        return std::nullopt;
    }

    ParsedCommand cmd;
    cmd.op = to_upper(op);

    std::string arg;
    while (iss >> arg) {
        cmd.args.push_back(arg);
    }

    return cmd;
}

}  // namespace trading
