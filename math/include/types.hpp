#pragma once
#include <setup.hpp>

namespace tiny::math
{
    // Vector 2d definitions
    using vector2d = vec<2, float>;
    using dvector2d = vec<2, double>;
    using ivector2d = vec<2, int>;
    using bvector2d = vec<2, bool>;

    // Vector 3d definitions
    using vector3d = vec<3, float>;
    using dvector3d = vec<3, double>;
    using ivector3d = vec<3, int>;
    using bvector3d = vec<3, bool>;

    // Vector 4d definitions
    using vector4d = vec<4, float>;
    using dvector4d = vec<4, double>;
    using ivector4d = vec<4, int>;
    using bvector4d = vec<4, bool>;

    // Matrix 2x2 definitions
    using matrix2x2 = mat<2, float>;
    using dmatrix2x2 = mat<2, double>;
    using imatrix2x2 = mat<2, int>;

    // Matrix 3x3 definitions
    using matrix3x3 = mat<3, float>;
    using dmatrix3x3 = mat<3, double>;
    using imatrix3x3 = mat<3, int>;

    // Matrix 4x4 definitions
    using matrix4x4 = mat<4, float>;
    using dmatrix4x4 = mat<4, double>;
    using imatrix4x4 = mat<4, int>;

    // Quaternions definitions
    using quaternion = quat<float>;
    using dquaternion = quat<double>; // supported, but in general not needed
}