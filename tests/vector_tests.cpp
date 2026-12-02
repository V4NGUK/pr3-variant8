#include "cli.hpp"
#include "machine.hpp"
#include "parser.hpp"
#include "test_support.hpp"

#include <array>
#include <filesystem>
#include <format>
#include <fstream>

namespace {

using Vector = std::array<std::uint32_t, 10>;

void check_vector(const std::filesystem::path& path, const Vector& left, const Vector& right) {
    std::ifstream source(path);
    test::require(static_cast<bool>(source), "Cannot open vector example");
    const auto program = uvm::parse(source);
    uvm::Machine machine(uvm::encode(program));
    machine.run();
    test::require(machine.executed() == 130, "Vector program instruction count");
    for (std::size_t i = 0; i < left.size(); ++i) {
        const auto offset = static_cast<std::uint32_t>(i);
        test::require(machine.read_memory(1000 + offset) == left[i], "First vector must be preserved");
        test::require(machine.read_memory(1100 + offset) == (left[i] <= right[i] ? 1U : 0U),
            "Second vector must contain X[i] <= Y[i]");
    }
    for (const auto address : {999U, 1010U, 1099U, 1110U, 1199U, 1201U}) {
        test::require(machine.read_memory(address) == 0, "Data outside vectors must be preserved");
    }
    for (std::size_t i = 0; i < program.size(); ++i) {
        test::require(machine.read_memory(static_cast<std::uint32_t>(i)) == uvm::encode_word(program[i]),
            "Vector program must not overwrite code");
    }
}

int run(const uvm::Arguments& arguments) {
    try {
        test::require(arguments.size() == 1, "Expected the examples directory");
        check_vector(arguments[0] / "vectors_mixed.asm",
            {5, 10, 15, 20, 0, 255, 42, 7, 100, 200},
            {5, 9, 16, 19, 1, 254, 42, 8, 99, 201});
        check_vector(arguments[0] / "vectors_equal.asm",
            {0, 1, 2, 7, 10, 42, 100, 128, 240, 255},
            {0, 1, 2, 7, 10, 42, 100, 128, 240, 255});
        check_vector(arguments[0] / "vectors_bounds.asm",
            {0, 255, 1, 254, 128, 127, 255, 0, 200, 50},
            {255, 0, 0, 255, 127, 128, 255, 0, 199, 51});
        std::cout << std::format("Passed {} vector checks\n", test::checks);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << std::format("Test failed: {}\n", error.what());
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
