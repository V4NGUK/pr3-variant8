#include "cli.hpp"
#include "parser.hpp"
#include "test_support.hpp"

#include <array>
#include <format>
#include <sstream>

namespace {

void parser_tests() {
    const auto program = uvm::parse(
        "acc = 240\nacc = mem[acc + 95]\nmem[368] = acc\nmem[606] = (mem[606] <= acc)\n");
    const uvm::Program expected{{uvm::Opcode::load, 240}, {uvm::Opcode::read, 95},
        {uvm::Opcode::store, 368}, {uvm::Opcode::less_equal, 606}};
    test::require(program == expected, "Specification fields");
    const std::array fields{"A=66, B=240", "A=67, B=95", "A=122, B=368", "A=77, B=606"};
    for (std::size_t i = 0; i < fields.size(); ++i) {
        test::require(uvm::format_fields(program[i]) == fields[i], "Field display");
    }
    test::require(uvm::parse("\xEF\xBB\xBF  # BOM\r\n\tacc=0 # comment\r\n").size() == 1, "BOM and CRLF");
    test::require(uvm::parse("\n # comment\n").empty(), "Empty program");
    test::require(uvm::parse("acc=255\nacc=mem[acc+65535]\nmem[262143]=acc\n"
        "mem[262143]=(mem[262143]<=acc)").size() == 4, "Maximum operands");
    test::require(uvm::parse("mem[0001]=(mem[1]<=acc)")[0].operand == 1, "Leading decimal zeros");
    const std::array invalid{"acc=-1", "acc=256", "acc=mem[acc+65536]", "mem[262144]=acc",
        "mem[262144]=(mem[262144]<=acc)", "acc=99999999999999999999999999999",
        "mem[2]=(mem[3]<=acc)", "ACC=1", "acc=1 garbage", "acc=0xFF", "acc=1; acc=2", "acc="};
    for (const auto* line : invalid) {
        test::rejects([line] { uvm::parse(line); }, "Line 1:");
    }
    test::rejects([] { uvm::parse("# comment\n\nacc=-1"); }, "Line 3:");
    std::istringstream broken;
    broken.setstate(std::ios::badbit);
    test::rejects([&] { uvm::parse(broken); }, "Cannot read");
}

void cli_tests() {
    const auto options = uvm::assembler_options({"source with spaces.asm", "output.bin", "--test"});
    test::require(options.test && options.source == "source with spaces.asm", "CLI options");
    test::require(!uvm::assembler_options({"a", "b"}).test, "Normal mode");
    test::rejects([] { uvm::assembler_options({}); }, "Usage:");
    test::rejects([] { uvm::assembler_options({"a"}); }, "Usage:");
    test::rejects([] { uvm::assembler_options({"a", "b", "--other"}); }, "Unknown option");
    test::rejects([] { uvm::assembler_options({"a", "b", "--test", "extra"}); }, "Usage:");
    test::rejects([] { uvm::operand_limit(static_cast<uvm::Opcode>(0)); }, "Unknown opcode");
}

}

int main() {
    try {
        parser_tests();
        cli_tests();
        std::cout << std::format("Passed {} checks\n", test::checks);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << std::format("Test failed: {}\n", error.what());
        return 1;
    }
}
