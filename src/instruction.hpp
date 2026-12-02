#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace uvm {

enum class Opcode : std::uint32_t {
    load = 66,
    read = 67,
    store = 122,
    less_equal = 77
};

struct Instruction {
    Opcode opcode;
    std::uint32_t operand;
    bool operator==(const Instruction&) const = default;
};

using Program = std::vector<Instruction>;

std::uint32_t operand_limit(Opcode opcode);
std::string format_fields(const Instruction& instruction);

}
