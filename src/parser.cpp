#include "parser.hpp"

#include <charconv>
#include <format>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>

namespace uvm {
namespace {

std::uint32_t number(const std::string& text, Opcode opcode) {
    std::uint32_t value = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{} || end != text.data() + text.size() || value > operand_limit(opcode)) {
        throw std::runtime_error(std::format("Operand must be in 0..{}", operand_limit(opcode)));
    }
    return value;
}

Instruction parse_line(const std::string& line) {
    static const std::regex load(R"(^\s*acc\s*=\s*([0-9]+)\s*$)");
    static const std::regex read(R"(^\s*acc\s*=\s*mem\s*\[\s*acc\s*\+\s*([0-9]+)\s*\]\s*$)");
    static const std::regex store(R"(^\s*mem\s*\[\s*([0-9]+)\s*\]\s*=\s*acc\s*$)");
    static const std::regex compare(
        R"(^\s*mem\s*\[\s*([0-9]+)\s*\]\s*=\s*\(\s*mem\s*\[\s*([0-9]+)\s*\]\s*<=\s*acc\s*\)\s*$)");
    std::smatch match;
    if (std::regex_match(line, match, load)) {
        return {Opcode::load, number(match[1], Opcode::load)};
    }
    if (std::regex_match(line, match, read)) {
        return {Opcode::read, number(match[1], Opcode::read)};
    }
    if (std::regex_match(line, match, store)) {
        return {Opcode::store, number(match[1], Opcode::store)};
    }
    if (std::regex_match(line, match, compare)) {
        const auto address = number(match[1], Opcode::less_equal);
        if (address != number(match[2], Opcode::less_equal)) {
            throw std::runtime_error("Comparison source and destination addresses must match");
        }
        return {Opcode::less_equal, address};
    }
    throw std::runtime_error("Invalid instruction syntax");
}

}

std::uint32_t operand_limit(Opcode opcode) {
    switch (opcode) {
    case Opcode::load: return 255;
    case Opcode::read: return 65535;
    case Opcode::store:
    case Opcode::less_equal: return 262143;
    }
    throw std::runtime_error("Unknown opcode");
}

std::string format_fields(const Instruction& instruction) {
    return std::format("A={}, B={}", static_cast<std::uint32_t>(instruction.opcode), instruction.operand);
}

Program parse(std::istream& source) {
    Program program;
    std::string line;
    std::size_t line_number = 0;
    while (std::getline(source, line)) {
        ++line_number;
        if (line_number == 1 && line.starts_with("\xEF\xBB\xBF")) {
            line.erase(0, 3);
        }
        const auto comment = line.find('#');
        if (comment != std::string::npos) {
            line.erase(comment);
        }
        if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }
        try {
            program.push_back(parse_line(line));
        } catch (const std::runtime_error& error) {
            throw std::runtime_error(std::format("Line {}: {}", line_number, error.what()));
        }
    }
    if (source.bad() || (source.fail() && !source.eof())) {
        throw std::runtime_error("Cannot read source program");
    }
    return program;
}

Program parse(std::string_view source) {
    std::istringstream input{std::string(source)};
    return parse(input);
}

}
