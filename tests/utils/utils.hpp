#include <random>
#include "setup.hpp"
#include <glm/glm.hpp>

class random
{
public: 
    explicit random(std::uint32_t seed = 0x12345678) : m_engine(seed)
    {
    }
    
    float next(float min, float max)
    {
        return std::uniform_real_distribution<float>(min, max)(m_engine); 
    }
    
private:
    std::mt19937 m_engine;
};

template <tiny::math::length_t L, tiny::math::arithmetic T>
constexpr tiny::math::vec<L, T> to_tiny(const glm::vec<L, T>& v)
{
    tiny::math::vec<L, T> result{};
    for (tiny::math::length_t i = 0; i < L; ++i)
        result[i] = v[i];
    return result;
}