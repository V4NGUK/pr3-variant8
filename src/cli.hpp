#pragma once

#include <filesystem>
#include <cstdint>
#include <vector>

namespace uvm {

using Arguments = std::vector<std::filesystem::path>;

struct AssemblerOptions {
    std::filesystem::path source;
    std::filesystem::path output;
    bool test = false;
};

AssemblerOptions assembler_options(const Arguments& arguments);

struct InterpreterOptions {
    std::filesystem::path source;
    std::filesystem::path output;
    std::uint32_t first;
    std::uint32_t last;
};

InterpreterOptions interpreter_options(const Arguments& arguments);

template <typename Character>
Arguments command_arguments(int count, Character* values[]) {
    Arguments result;
    for (int i = 1; i < count; ++i) {
        result.emplace_back(values[i]);
    }
    return result;
}

}
