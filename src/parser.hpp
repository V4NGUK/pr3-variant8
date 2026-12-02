#pragma once

#include "instruction.hpp"

#include <istream>
#include <string_view>

namespace uvm {

Program parse(std::istream& source);
Program parse(std::string_view source);

}
