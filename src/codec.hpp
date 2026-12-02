#pragma once

#include "instruction.hpp"

#include <array>
#include <string>
#include <vector>

namespace uvm {

using Bytes = std::vector<std::uint8_t>;
using EncodedInstruction = std::array<std::uint8_t, 4>;

std::uint32_t encode_word(const Instruction& instruction);
Instruction decode_word(std::uint32_t word);
EncodedInstruction encode(const Instruction& instruction);
Bytes encode(const Program& program);
std::string format_bytes(const Instruction& instruction);

}
