#include "cli.hpp"
#include "io.hpp"
#include "machine.hpp"

#include <format>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace {

int run(const uvm::Arguments& arguments) {
    if (arguments.size() == 1 && arguments[0] == "--help") {
        std::cout << "Usage: interpreter <program.bin> <dump.csv> <first> <last>\n";
        return 0;
    }
    try {
        const auto options = uvm::interpreter_options(arguments);
        uvm::ensure_distinct_files(options.source, options.output);
        uvm::Machine machine(uvm::read_binary(options.source));
        machine.run();
        std::ofstream output(options.output, std::ios::binary);
        if (!output) {
            throw std::runtime_error("Cannot open memory dump file");
        }
        machine.dump_csv(output, options.first, options.last);
        output.close();
        if (!output) {
            throw std::runtime_error("Cannot write memory dump file");
        }
        std::cout << std::format("Executed instructions: {}\nAccumulator: {}\n",
            machine.executed(), machine.accumulator());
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
