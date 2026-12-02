#include "cli.hpp"

#include <stdexcept>

namespace uvm {

AssemblerOptions assembler_options(const Arguments& arguments) {
    if (arguments.size() < 2 || arguments.size() > 3) {
        throw std::runtime_error("Usage: assembler <source.asm> <output.bin> [--test]");
    }
    if (arguments.size() == 3 && arguments[2] != "--test") {
        throw std::runtime_error("Unknown option; expected --test");
    }
    return {arguments[0], arguments[1], arguments.size() == 3};
}

}
