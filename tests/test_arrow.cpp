// =====================================================================
// Tests de Arrow
//
// Compilacion:
//   cmake -S . -B build -DMULTIVERSO_TESTS=ON
//   cmake --build build
//   ctest --test-dir build --output-on-failure -L unit
//
// =====================================================================
#include <cmath>

#include <catch2/catch_test_macros.hpp>

#include "core/Arrow.hpp"
#include "core/Node.hpp"

namespace {
constexpr float EPS = 1e-4f;

glm::vec3 arrowDirection(const glm::mat4& transform) {
    const glm::vec4 base   = transform * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
    const glm::vec4 punta  = transform * glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);
    const glm::vec3 dir(punta.x - base.x, punta.y - base.y, punta.z - base.z);
    const float len = glm::length(dir);
    return len > EPS ? dir / len : dir;
}

bool isIdentity(const glm::mat4& m) {
    const glm::mat4 id(1.0f);
    for (uint32_t c = 0; c < 4; ++c) {
        for (uint32_t r = 0; r < 4; ++r) {
            if (std::abs(m[c][r] - id[c][r]) > EPS) return false;
        }
    }
    return true;
}
}

TEST_CASE("Arrow sin origen o destino produce identidad (escenario de error)", "[unit][arrow]") {
    Node destino(1, 0, 0, 0);
    destino._posicion = glm::vec3(0.0f, 2.0f, 0.0f);

    Arrow sinOrigen(nullptr, &destino);
    REQUIRE(isIdentity(sinOrigen._transform));

    Node origen(0, 0, 0, 0);
    origen._posicion = glm::vec3(0.0f, 0.0f, 0.0f);

    Arrow sinDestino(&origen, nullptr);
    REQUIRE(isIdentity(sinDestino._transform));

    Arrow sinNada(nullptr, nullptr);
    REQUIRE(isIdentity(sinNada._transform));
}

TEST_CASE("Arrow con nodos en la misma posicion produce identidad (caso borde)", "[unit][arrow]") {
    Node origen(0, 0, 0, 0);
    Node destino(1, 0, 0, 0);
    origen._posicion  = glm::vec3(3.0f, -1.0f, 2.0f);
    destino._posicion = origen._posicion;

    Arrow a(&origen, &destino);
    REQUIRE(isIdentity(a._transform));
}

TEST_CASE("Arrow hacia -Y (antiparalela a +Y, R-10)", "[unit][arrow][r10]") {
    Node origen(0, 0, 0, 0);
    Node destino(1, 0, 0, 0);
    origen._posicion  = glm::vec3(0.0f, 2.0f, 0.0f);
    destino._posicion = glm::vec3(0.0f, -2.0f, 0.0f);

    Arrow a(&origen, &destino);
    REQUIRE_FALSE(isIdentity(a._transform));

    const glm::vec3 dir = arrowDirection(a._transform);
    REQUIRE(dir.y < -1.0f + EPS);
    REQUIRE(std::abs(dir.x) < EPS);
    REQUIRE(std::abs(dir.z) < EPS);
}

TEST_CASE("Arrow hacia +Y no se invierte (control del fix R-10)", "[unit][arrow][r10]") {
    Node origen(0, 0, 0, 0);
    Node destino(1, 0, 0, 0);
    origen._posicion  = glm::vec3(0.0f, -2.0f, 0.0f);
    destino._posicion = glm::vec3(0.0f, 2.0f, 0.0f);

    Arrow a(&origen, &destino);
    const glm::vec3 dir = arrowDirection(a._transform);
    REQUIRE(dir.y > 1.0f - EPS);
    REQUIRE(std::abs(dir.x) < EPS);
    REQUIRE(std::abs(dir.z) < EPS);
}

TEST_CASE("Arrow direccion generica conserva la orientacion origen-destino", "[unit][arrow]") {
    Node origen(0, 0, 0, 0);
    Node destino(1, 0, 0, 0);
    origen._posicion  = glm::vec3(0.0f, 0.0f, 0.0f);
    destino._posicion = glm::vec3(1.0f, 2.0f, 3.0f);

    Arrow a(&origen, &destino);
    const glm::vec3 dir = arrowDirection(a._transform);
    const glm::vec3 expected = glm::normalize(destino._posicion - origen._posicion);

    REQUIRE(std::abs(dir.x - expected.x) < 1e-3f);
    REQUIRE(std::abs(dir.y - expected.y) < 1e-3f);
    REQUIRE(std::abs(dir.z - expected.z) < 1e-3f);
}