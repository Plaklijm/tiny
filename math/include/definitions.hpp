#pragma once
#include <numbers>
#include "setup.hpp"

namespace tiny::math
{
    // Useful definitions
    template<floating_point T>
    inline constexpr T pi = std::numbers::pi_v<T>;
    
    template<floating_point T>
    inline constexpr T half_pi = pi<T> / T{2};
    
    template <floating_point T>
    inline constexpr T deg_to_rad = pi<T> / T{180};
    
    template <floating_point T>
    inline constexpr T rad_to_deg = T{180} / pi<T>;
}
