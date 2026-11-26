#pragma once
#include <format>
#include <ostream>
#include <string>
#include "vec.hpp"
#include "mat.hpp"

namespace tiny::math
{
    template <length_t L, arithmetic T>
    std::string to_string(const vec<L, T>& v)
    {
        std::string result = "{";
        for (length_t i = 0; i < L; ++i)
        {
            if (i > 0) { result += ", "; }
            result += std::format("{:.2f}", v[i], 2);
        }
        result += "}";
        return result;
    }
    
    template <length_t L, arithmetic T>
    std::string to_string(const mat<L, T>& m)
    {
        std::string result;
        for (length_t i = 0; i < L; ++i)
        {
            result += to_string(m[i]);
            result += '\n';
        }
        return result;
    }

    template <length_t L, arithmetic T>
    std::ostream& operator<<(std::ostream& os, const vec<L, T>& v) { return os << to_string(v); }
    
    template <length_t L, arithmetic T>
    std::ostream& operator<<(std::ostream& os, const mat<L, T>& m) { return os << to_string(m); }
}
