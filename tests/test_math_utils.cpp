// =====================================================================
// Suite unitaria de MathUtils.
//
// Compilacion:
//   cmake -S . -B build -DMULTIVERSO_TESTS=ON
//   cmake --build build
//   ctest --test-dir build --output-on-failure -L unit
//
// =====================================================================
#include <cmath>

#include <catch2/catch_test_macros.hpp>

#include "utils/MathUtils.hpp"

TEST_CASE("levelToColor genera color valido para nivel 0", "[unit][math_utils]") {
    glm::vec3 color = MathUtils::levelToColor(0.0f, 4.0f);
    
    REQUIRE((color.x >= 0.0f && color.x <= 1.0f));
    REQUIRE((color.y >= 0.0f && color.y <= 1.0f));
    REQUIRE((color.z >= 0.0f && color.z <= 1.0f));
}

TEST_CASE("levelToColor genera colores distintos para niveles distintos", "[unit][math_utils]") {
    glm::vec3 color0 = MathUtils::levelToColor(0.0f, 4.0f);
    glm::vec3 color1 = MathUtils::levelToColor(1.0f, 4.0f);
    glm::vec3 color2 = MathUtils::levelToColor(2.0f, 4.0f);
    
    REQUIRE_FALSE(color0 == color1);
    REQUIRE_FALSE(color1 == color2);
    REQUIRE_FALSE(color0 == color2);
}

TEST_CASE("levelToColor con maxLevel personalizado", "[unit][math_utils]") {
    glm::vec3 color = MathUtils::levelToColor(5.0f, 10.0f);
    
    REQUIRE((color.x >= 0.0f && color.x <= 1.0f));
    REQUIRE((color.y >= 0.0f && color.y <= 1.0f));
    REQUIRE((color.z >= 0.0f && color.z <= 1.0f));
}

TEST_CASE("levelToColor con saturacion y valor personalizados", "[unit][math_utils]") {
    glm::vec3 color = MathUtils::levelToColor(2.0f, 4.0f, 0.5f, 0.8f);
    
    REQUIRE((color.x >= 0.0f && color.x <= 1.0f));
    REQUIRE((color.y >= 0.0f && color.y <= 1.0f));
    REQUIRE((color.z >= 0.0f && color.z <= 1.0f));
}

TEST_CASE("levelToColor es determinista", "[unit][math_utils]") {
    glm::vec3 color1 = MathUtils::levelToColor(3.0f, 5.0f);
    glm::vec3 color2 = MathUtils::levelToColor(3.0f, 5.0f);
    
    REQUIRE(color1.x == color2.x);
    REQUIRE(color1.y == color2.y);
    REQUIRE(color1.z == color2.z);
}

TEST_CASE("Arithmetic concept es valido para tipos aritmeticos", "[unit][math_utils]") {
    STATIC_REQUIRE(MathUtils::Arithmetic<int>);
    STATIC_REQUIRE(MathUtils::Arithmetic<float>);
    STATIC_REQUIRE(MathUtils::Arithmetic<double>);
    STATIC_REQUIRE(MathUtils::Arithmetic<char>);
}

TEST_CASE("Arithmetic concept rechaza tipos no aritmeticos", "[unit][math_utils]") {
    struct NonArithmetic {};
    
    STATIC_REQUIRE_FALSE(MathUtils::Arithmetic<NonArithmetic>);
    STATIC_REQUIRE_FALSE(MathUtils::Arithmetic<std::string>);
}

TEST_CASE("levelToColor cubre todos los rangos de hue", "[unit][math_utils]") {
    for (float nivel = 0.0f; nivel < 6.0f; ++nivel) {
        glm::vec3 color = MathUtils::levelToColor(nivel, 6.0f);
        
        REQUIRE((color.x >= 0.0f && color.x <= 1.0f));
        REQUIRE((color.y >= 0.0f && color.y <= 1.0f));
        REQUIRE((color.z >= 0.0f && color.z <= 1.0f));
    }
}

TEST_CASE("levelToColor con nivel negativo", "[unit][math_utils]") {
    glm::vec3 color = MathUtils::levelToColor(-1.0f, 4.0f);
    
    SUCCEED("levelToColor con nivel negativo no crashea");
}