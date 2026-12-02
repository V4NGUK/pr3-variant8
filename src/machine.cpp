#include "machine.hpp"

#include <format>
#include <stdexcept>

namespace uvm {

Machine::Machine(const Bytes& program) : memory_(memory_size, 0), program_size_(program.size() / 4) {
    if (program.size() % 4 != 0) {
        throw std::runtime_error("Truncated instruction: binary size must be divisible by 4");
    }
    if (program_size_ > memory_size) {
        throw std::runtime_error("Program exceeds memory capacity");
    }
    for (std::size_t i = 0; i < program_size_; ++i) {
        for (std::size_t byte = 0; byte < 4; ++byte) {
            memory_[i] |= static_cast<std::uint32_t>(program[4 * i + byte]) << (8 * byte);
        }
    }
}

void Machine::execute(const Instruction& instruction) {
    switch (instruction.opcode) {
    case Opcode::load:
        accumulator_ = instruction.operand;
        break;
    case Opcode::read: {
        const auto address = static_cast<std::uint64_t>(accumulator_) + instruction.operand;
        if (address >= memory_size) {
            throw std::runtime_error("Effective read address is outside memory");
        }
        accumulator_ = memory_[static_cast<std::size_t>(address)];
        break;
    }
    case Opcode::store:
        memory_[instruction.operand] = accumulator_;
        break;
    case Opcode::less_equal:
        memory_[instruction.operand] = memory_[instruction.operand] <= accumulator_ ? 1U : 0U;
        break;
    }
}

void Machine::run() {
    while (pc_ < program_size_) {
        try {
            execute(decode_word(memory_[pc_]));
        } catch (const std::exception& error) {
            throw std::runtime_error(std::format("PC {}: {}", pc_, error.what()));
        }
        ++pc_;
    }
}

std::uint32_t Machine::accumulator() const {
    return accumulator_;
}

std::size_t Machine::executed() const {
    return pc_;
}

std::uint32_t Machine::read_memory(std::uint32_t address) const {
    if (address >= memory_size) {
        throw std::runtime_error("Memory address is outside memory");
    }
    return memory_[address];
}

void Machine::dump_csv(std::ostream& output, std::uint32_t first, std::uint32_t last) const {
    if (first > last || last >= memory_size) {
        throw std::runtime_error("Invalid memory dump range");
    }
    output << "address,value\n";
    for (auto address = first; address <= last; ++address) {
        output << std::format("{},{}\n", address, memory_[address]);
    }
    if (!output) {
        throw std::runtime_error("Cannot write memory dump");
    }
}

}
