#pragma once

#include "codec.hpp"

#include <filesystem>

namespace uvm {

void ensure_distinct_files(const std::filesystem::path& input, const std::filesystem::path& output);
void write_binary(const std::filesystem::path& path, const Bytes& bytes);
Bytes read_binary(const std::filesystem::path& path);

}
