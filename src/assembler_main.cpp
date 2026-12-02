#include "cli.hpp"
#include "codec.hpp"
#include "io.hpp"
#include "parser.hpp"

#include <format>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {

int run(const uvm::Arguments& arguments) {
    if (arguments.size() == 1 && arguments[0] == "--help") {
        std::cout << "Usage: assembler <source.asm> <output.bin> [--test]\n";
        return 0;
    }
    try {
        const auto options = uvm::assembler_options(arguments);
        uvm::ensure_distinct_files(options.source, options.output);
        std::ifstream source(options.source);
        if (!source) {
            throw std::runtime_error("Cannot open source program");
        }
        const auto program = uvm::parse(source);
        const auto bytes = uvm::encode(program);
        uvm::write_binary(options.output, bytes);
        std::cout << std::format("Assembled instructions: {}\n", program.size());
        if (options.test) {
            for (const auto& instruction : program) {
                std::cout << uvm::format_bytes(instruction) << '\n';
            }
        }
        return 0;
    } catch (const std::exception& error) {
        std::cerr << std::format("Error: {}\n", error.what());
        return 1;
    }
}

}

#ifdef _WIN32
int wmain(int argc, wchar_t* argv[]) {
#else
int main(int argc, char* argv[]) {
#endif
    return run(uvm::command_arguments(argc, argv));
}
