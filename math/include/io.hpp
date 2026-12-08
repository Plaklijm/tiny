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
            if constexpr (std::floating_point<T>)
                std::format_to(std::back_inserter(result), "{:.2f}", v[i]);
            else
                std::format_to(std::back_inserter(result), "{}", v[i]);
            if (i < L - 1) { result += ", "; }
        }
        result += "}";
        return result;
    }

    template <length_t L, arithmetic T>
    std::string to_string(const mat<L, T>& m)
    {
        std::string result;
        for (length_t r = 0; r < L; ++r)
        {
            result += "{";
            for (length_t c = 0; c < L; ++c)
            {
                if constexpr (std::floating_point<T>)
                    std::format_to(std::back_inserter(result), "{:.2f}", m[c][r]);
                else
                    std::format_to(std::back_inserter(result), "{}", m[c][r]);
                if (c < L - 1) { result += ", "; }
            }
            result += "}\n";
        }
        result += '\n';
        return result;
    }

    template <floating_point T>
    std::string to_string(const quat<T>& q)
    {
        std::string result = "{";
        for (length_t i = 0; i < 4; ++i) // we know a quat is always 4 long
        {
            std::format_to(std::back_inserter(result), "{:.2f}", q[i]);
            if (i < 3) { result += ", "; }
        }
        result += "}";
        return result;
    }

    template <length_t L, arithmetic T>
    std::ostream& operator<<(std::ostream& os, const vec<L, T>& v) { return os << to_string(v); }

    template <length_t L, arithmetic T>
    std::ostream& operator<<(std::ostream& os, const mat<L, T>& m) { return os << to_string(m); }

    template <floating_point T>
    std::ostream& operator<<(std::ostream& os, const quat<T>& q) { return os << to_string(q); }
}
