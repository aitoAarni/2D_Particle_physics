#pragma once
#include <string>
#include <string_view>

bool is_digit(std::string_view str) {
    for (const auto ch : str) {
        if (ch < 48 || ch > 57) {
            return false;
        }
    }
    return true;
}

