#pragma once
#include <format>
#include <ostream>
#include <string>
#include "vec.hpp"

namespace tiny::math
{
    template <length_t L, arithmetic T>
    std::string to_string(const vec<L, T>& v)
    {
        std::string result = "(";
        for (length_t i = 0; i < L; ++i)
        {
            if (i > 0) { result += ", "; }
            result += std::format("{:.2f}", v[i], 2);
        }
        result += ")";
        return result;
    }

    template <length_t L, arithmetic T>
    std::ostream& operator<<(std::ostream& os, const vec<L, T>& v) { return os << to_string(v); }
}
