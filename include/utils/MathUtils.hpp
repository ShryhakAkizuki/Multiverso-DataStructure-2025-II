#pragma once
#include <glm/glm.hpp>
#include <concepts>

namespace MathUtils {
    // Conceptos C++20
    template<typename T>
    concept Arithmetic = std::is_arithmetic_v<T>;
    
    // Generación de colores por nivel (HSV to RGB)
    [[nodiscard]] static glm::vec3 levelToColor(float level, float maxLevel, 
                                               float saturation = 0.8f, 
                                               float value = 1.0f) {
        float hue = level / (maxLevel + 1.0f);
        float c = value * saturation;
        float m = value - c;
        float x = c * (1.0f - std::abs(std::fmod(hue * 6.0f, 2.0f) - 1.0f));
        
        if (hue < 1.0f / 6.0f) return {c + m, x + m, m};
        else if (hue < 2.0f / 6.0f) return {x + m, c + m, m};
        else if (hue < 3.0f / 6.0f) return {m, c + m, x + m};
        else if (hue < 4.0f / 6.0f) return {m, x + m, c + m};
        else if (hue < 5.0f / 6.0f) return {x + m, m, c + m};
        else return {c + m, m, x + m};
    }
}