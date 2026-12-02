#pragma once

#include <filesystem>
#include <vector>

namespace uvm {

using Arguments = std::vector<std::filesystem::path>;

struct AssemblerOptions {
    std::filesystem::path source;
    std::filesystem::path output;
    bool test = false;
};

AssemblerOptions assembler_options(const Arguments& arguments);

template <typename Character>
Arguments command_arguments(int count, Character* values[]) {
    Arguments result;
    for (int i = 1; i < count; ++i) {
        result.emplace_back(values[i]);
    }
    return result;
}

}
