#include "codec.hpp"

#include <format>
#include <stdexcept>

namespace uvm {

std::uint32_t encode_word(const Instruction& instruction) {
    if (instruction.operand > operand_limit(instruction.opcode)) {
        throw std::runtime_error("Operand exceeds instruction field width");
    }
    return static_cast<std::uint32_t>(instruction.opcode) | (instruction.operand << 7);
}

EncodedInstruction encode(const Instruction& instruction) {
    const auto word = encode_word(instruction);
    EncodedInstruction bytes{};
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        bytes[i] = static_cast<std::uint8_t>((word >> (8 * i)) & 0xFF);
    }
    return bytes;
}

Instruction decode_word(std::uint32_t word) {
    const auto opcode = static_cast<Opcode>(word & 0x7F);
    const auto operand = word >> 7;
    if (operand > operand_limit(opcode)) {
        throw std::runtime_error("Nonzero reserved instruction bits");
    }
    return {opcode, operand};
}

Bytes encode(const Program& program) {
    if (program.size() > memory_size) {
        throw std::runtime_error("Program exceeds memory capacity");
    }
    Bytes result;
    for (const auto& instruction : program) {
        const auto bytes = encode(instruction);
        result.insert(result.end(), bytes.begin(), bytes.end());
    }
    return result;
}

std::string format_bytes(const Instruction& instruction) {
    const auto bytes = encode(instruction);
    return std::format("0x{:02X}, 0x{:02X}, 0x{:02X}, 0x{:02X}", bytes[0], bytes[1], bytes[2], bytes[3]);
}

}
