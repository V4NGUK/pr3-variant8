#include "cli.hpp"
#include "instruction.hpp"

#include <charconv>
#include <stdexcept>
#include <string>

namespace uvm {
namespace {

std::uint32_t address(const std::filesystem::path& argument) {
    const auto utf8 = argument.u8string();
    const std::string text(utf8.begin(), utf8.end());
    std::uint32_t value = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{} || end != text.data() + text.size() || value >= memory_size) {
        throw std::runtime_error("Dump address must be a decimal integer in 0..262143");
    }
    return value;
}

}

AssemblerOptions assembler_options(const Arguments& arguments) {
    if (arguments.size() < 2 || arguments.size() > 3) {
        throw std::runtime_error("Usage: assembler <source.asm> <output.bin> [--test]");
    }
    if (arguments.size() == 3 && arguments[2] != "--test") {
        throw std::runtime_error("Unknown option; expected --test");
    }
    return {arguments[0], arguments[1], arguments.size() == 3};
}

InterpreterOptions interpreter_options(const Arguments& arguments) {
    if (arguments.size() != 4) {
        throw std::runtime_error("Usage: interpreter <program.bin> <dump.csv> <first> <last>");
    }
    const auto first = address(arguments[2]);
    const auto last = address(arguments[3]);
    if (first > last) {
        throw std::runtime_error("Dump range start must not exceed its end");
    }
    return {arguments[0], arguments[1], first, last};
}

}
