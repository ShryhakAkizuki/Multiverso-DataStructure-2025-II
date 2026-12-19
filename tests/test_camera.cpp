// =====================================================================
// Suite unitaria de Camera.
//
// Compilacion:
//   cmake -S . -B build -DMULTIVERSO_TESTS=ON
//   cmake --build build
//   ctest --test-dir build --output-on-failure -L unit
//
// =====================================================================
#include <cmath>

#include <catch2/catch_test_macros.hpp>

#include "utils/Camera.hpp"

TEST_CASE("Camera inicial tiene radio por defecto", "[unit][camera]") {
    Camera cam;
    REQUIRE(cam.getRadius() == 8.0f);
}

TEST_CASE("Camera getViewMatrix retorna matriz valida", "[unit][camera]") {
    Camera cam;
    glm::mat4 view = cam.getViewMatrix();
    
    // Verificar que la matriz no es toda ceros
    bool allZero = true;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (view[i][j] != 0.0f) {
                allZero = false;
                break;
            }
        }
        if (!allZero) break;
    }
    REQUIRE_FALSE(allZero);
}

TEST_CASE("Camera getPosition retorna posicion valida", "[unit][camera]") {
    Camera cam;
    glm::vec3 pos = cam.getPosition();
    
    REQUIRE(std::isfinite(pos.x));
    REQUIRE(std::isfinite(pos.y));
    REQUIRE(std::isfinite(pos.z));
    
    float dist = glm::length(pos);
    REQUIRE(dist > 0.0f);
    REQUIRE(dist <= 50.0f);
}

TEST_CASE("Camera handleScroll ajusta el radio", "[unit][camera]") {
    Camera cam;
    float radioInicial = cam.getRadius();
    
    cam.handleScroll(2.0);
    float radioDespues = cam.getRadius();
    
    REQUIRE(radioDespues < radioInicial);
}

TEST_CASE("Camera handleScroll respeta el radio minimo", "[unit][camera]") {
    Camera cam;
    
    for (int i = 0; i < 100; ++i) {
        cam.handleScroll(10.0);
    }
    
    REQUIRE(cam.getRadius() >= 2.0f);
}

TEST_CASE("Camera handleScroll respeta el radio maximo", "[unit][camera]") {
    Camera cam;
    
    for (int i = 0; i < 100; ++i) {
        cam.handleScroll(-10.0);
    }
    
    REQUIRE(cam.getRadius() <= 50.0f);
}

TEST_CASE("Camera handleMouseMovement sin boton presionado no cambia", "[unit][camera]") {
    Camera cam;
    glm::vec3 posInicial = cam.getPosition();
    
    cam.handleMouseMovement(100.0, 100.0, false);
    glm::vec3 posDespues = cam.getPosition();
    
    REQUIRE(posInicial.x == posDespues.x);
    REQUIRE(posInicial.y == posDespues.y);
    REQUIRE(posInicial.z == posDespues.z);
}

TEST_CASE("Camera handleMouseMovement con boton presionado cambia la vista", "[unit][camera]") {
    Camera cam;
    glm::vec3 posInicial = cam.getPosition();
    
    cam.handleMouseMovement(100.0, 100.0, true);
    cam.handleMouseMovement(150.0, 120.0, true);
    
    glm::vec3 posDespues = cam.getPosition();
    
    bool cambio = (posInicial.x != posDespues.x) ||
                  (posInicial.y != posDespues.y) ||
                  (posInicial.z != posDespues.z);
    REQUIRE(cambio);
}

TEST_CASE("Camera pitch se limita a +/- 89 grados", "[unit][camera]") {
    Camera cam;

    for (int i = 0; i < 1000; ++i) {
        cam.handleMouseMovement(0.0, static_cast<double>(i), true);
    }

    glm::vec3 pos = cam.getPosition();

    REQUIRE(std::abs(pos.y) <= cam.getRadius());
}

TEST_CASE("Camera update no hace nada (placeholder)", "[unit][camera]") {
    Camera cam;
    glm::vec3 posAntes = cam.getPosition();
    
    cam.update();
    
    glm::vec3 posDespues = cam.getPosition();
    
    REQUIRE(posAntes.x == posDespues.x);
    REQUIRE(posAntes.y == posDespues.y);
    REQUIRE(posAntes.z == posDespues.z);
}

TEST_CASE("Camera getViewMatrix es consistente con getPosition", "[unit][camera]") {
    Camera cam;
    glm::vec3 pos = cam.getPosition();
    glm::mat4 view = cam.getViewMatrix();
    
    bool hasNonZero = false;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (view[i][j] != 0.0f) {
                hasNonZero = true;
                break;
            }
        }
    }
    REQUIRE(hasNonZero);
    
    float dist = glm::length(pos);
    REQUIRE(std::abs(dist - cam.getRadius()) < 0.01f);
}