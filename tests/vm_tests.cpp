#include "cli.hpp"
#include "machine.hpp"
#include "parser.hpp"
#include "test_support.hpp"

#include <format>
#include <sstream>

namespace {

uvm::Machine execute(std::string_view source) {
    uvm::Machine machine(uvm::encode(uvm::parse(source)));
    machine.run();
    return machine;
}

void decoding_tests() {
    for (const auto opcode : {uvm::Opcode::load, uvm::Opcode::read, uvm::Opcode::store, uvm::Opcode::less_equal}) {
        for (const auto value : {0U, 1U, uvm::operand_limit(opcode)}) {
            const uvm::Instruction instruction{opcode, value};
            test::require(uvm::decode_word(uvm::encode_word(instruction)) == instruction, "Decode round trip");
        }
        const auto invalid = static_cast<std::uint32_t>(opcode) | ((uvm::operand_limit(opcode) + 1) << 7);
        test::rejects([invalid] { uvm::decode_word(invalid); }, "reserved");
    }
    test::rejects([] { uvm::decode_word(0); }, "Unknown opcode");
    test::rejects([] { uvm::Machine bad({0x42, 0, 0}); }, "divisible by 4");
    test::rejects([] { uvm::Machine bad(uvm::Bytes(static_cast<std::size_t>(uvm::memory_size) * 4 + 4)); },
        "memory capacity");
    test::rejects([] { uvm::encode(uvm::Program(uvm::memory_size + 1, {uvm::Opcode::load, 0})); },
        "memory capacity");
}

void memory_tests() {
    auto machine = execute("acc=240\nmem[512]=acc\nacc=2\nacc=mem[acc+510]\nmem[600]=acc");
    test::require(machine.accumulator() == 240 && machine.executed() == 5, "Execution cycle");
    test::require(machine.read_memory(512) == 240 && machine.read_memory(600) == 240, "Copy and offset");
    test::require(machine.read_memory(0) == 0x7842, "Unified code and data memory");
    test::require(machine.read_memory(601) == 0, "Uninitialized data is zero");
    machine.run();
    test::require(machine.executed() == 5, "Completed run is not restarted");
    auto self_modifying = execute("acc=66\nmem[3]=acc\nacc=9\nacc=7");
    test::require(self_modifying.accumulator() == 0, "Fetch observes modified instructions");
    auto code_read = execute("acc=0\nacc=mem[acc+0]");
    test::require(code_read.accumulator() == 66, "Instructions can be read as data");
    auto last = execute("acc=255\nmem[262143]=acc");
    test::require(last.read_memory(262143) == 255, "Last writable address");
    test::rejects([&last] { last.read_memory(262144); }, "outside memory");
    test::rejects([] { execute("acc=0\nacc=mem[acc+3]\nacc=mem[acc+65535]\nmem[262143]=acc"); },
        "PC 2: Effective read address");
    test::rejects([] { uvm::Machine bad({0, 0, 0, 0}); bad.run(); }, "PC 0: Unknown opcode");
    test::rejects([] { uvm::Machine bad({0x42, 0x80, 0, 0}); bad.run(); }, "reserved");
}

void comparison_tests() {
    for (const auto left : {0, 1, 7, 128, 255}) {
        for (const auto right : {0, 1, 7, 128, 255}) {
            const auto machine = execute(std::format(
                "acc=99\nmem[601]=acc\nacc={}\nmem[600]=acc\nacc={}\nmem[600]=(mem[600]<=acc)", left, right));
            test::require(machine.read_memory(600) == (left <= right ? 1U : 0U), "Comparison result");
            test::require(machine.accumulator() == static_cast<std::uint32_t>(right), "Comparison preserves acc");
            test::require(machine.read_memory(601) == 99, "Comparison preserves adjacent memory");
        }
    }
    const auto maximum = execute("acc=255\nmem[262143]=acc\nmem[262143]=(mem[262143]<=acc)");
    test::require(maximum.read_memory(262143) == 1, "Comparison at last address");
    const auto code = execute("acc=0\nacc=mem[acc+0]\nmem[600]=acc\nacc=1\nmem[600]=(mem[600]<=acc)");
    test::require(code.read_memory(600) == 0, "Comparison of values read from code memory");
}

void dump_tests() {
    const auto machine = execute("acc=5\nmem[600]=acc");
    std::ostringstream csv;
    machine.dump_csv(csv, 600, 601);
    test::require(csv.str() == "address,value\n600,5\n601,0\n", "CSV contents and inclusive bounds");
    test::rejects([&] { machine.dump_csv(csv, 2, 1); }, "range");
    test::rejects([&] { machine.dump_csv(csv, 0, 262144); }, "range");
    std::ostringstream broken;
    broken.setstate(std::ios::badbit);
    test::rejects([&] { machine.dump_csv(broken, 0, 0); }, "Cannot write");
    const auto empty = execute("");
    test::require(empty.executed() == 0 && empty.accumulator() == 0, "Empty execution");
    std::ostringstream last;
    empty.dump_csv(last, 262143, 262143);
    test::require(last.str() == "address,value\n262143,0\n", "Last dump address");
}

void options_tests() {
    const auto options = uvm::interpreter_options({"a", "b", "0", "262143"});
    test::require(options.first == 0 && options.last == 262143, "Interpreter options");
    test::rejects([] { uvm::interpreter_options({}); }, "Usage:");
    test::rejects([] { uvm::interpreter_options({"a", "b", "2", "1"}); }, "range");
    for (const auto* invalid : {"-1", "+1", "1x", "0x10", "262144", "99999999999999999", ""}) {
        test::rejects([invalid] { uvm::interpreter_options({"a", "b", invalid, "262143"}); }, "decimal integer");
    }
}

}

int main() {
    try {
        decoding_tests();
        memory_tests();
        comparison_tests();
        dump_tests();
        options_tests();
        std::cout << std::format("Passed {} VM checks\n", test::checks);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << std::format("Test failed: {}\n", error.what());
        return 1;
    }
}
