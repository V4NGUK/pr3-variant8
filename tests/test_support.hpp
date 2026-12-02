#pragma once

#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

namespace test {

inline int checks = 0;

inline void require(bool condition, std::string_view description) {
    ++checks;
    if (!condition) {
        throw std::runtime_error(std::string(description));
    }
}

inline void rejects(const std::function<void()>& action, std::string_view text) {
    bool caught = false;
    try {
        action();
    } catch (const std::exception& error) {
        caught = true;
        require(std::string(error.what()).find(text) != std::string::npos, "Unexpected error message");
    }
    require(caught, "Expected an error");
}

}
