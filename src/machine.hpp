#pragma once

#include "codec.hpp"

#include <cstddef>
#include <ostream>

namespace uvm {

class Machine {
public:
    explicit Machine(const Bytes& program);
    void run();
    std::uint32_t accumulator() const;
    std::size_t executed() const;
    std::uint32_t read_memory(std::uint32_t address) const;
    void dump_csv(std::ostream& output, std::uint32_t first, std::uint32_t last) const;

private:
    void execute(const Instruction& instruction);
    std::vector<std::uint32_t> memory_;
    std::uint32_t accumulator_ = 0;
    std::size_t pc_ = 0;
    std::size_t program_size_ = 0;
};

}
