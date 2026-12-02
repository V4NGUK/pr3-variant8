#include "io.hpp"

#include <fstream>
#include <stdexcept>

namespace uvm {

void ensure_distinct_files(const std::filesystem::path& input, const std::filesystem::path& output) {
    namespace fs = std::filesystem;
    const bool same_existing = fs::exists(input) && fs::exists(output) && fs::equivalent(input, output);
    if (same_existing || fs::weakly_canonical(input) == fs::weakly_canonical(output)) {
        throw std::runtime_error("Input and output must be different files");
    }
}

void write_binary(const std::filesystem::path& path, const Bytes& bytes) {
    std::ofstream output(path, std::ios::binary);
    if (!output) {
        throw std::runtime_error("Cannot open binary output file");
    }
    for (const auto byte : bytes) {
        output.put(static_cast<char>(byte));
    }
    output.close();
    if (!output) {
        throw std::runtime_error("Cannot write binary output file");
    }
}

}
