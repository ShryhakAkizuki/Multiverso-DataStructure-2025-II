// =====================================================================
// Suite unitaria de Geometry.
//
// Compilacion:
//   cmake -S . -B build -DMULTIVERSO_TESTS=ON
//   cmake --build build
//   ctest --test-dir build --output-on-failure -L unit
//
// =====================================================================
#include <cmath>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include "graphics/Geometry.hpp"

TEST_CASE("generateSphereVertices retorna vertices en numero valido", "[unit][geometry]") {
    const unsigned int stacks = 16;
    const unsigned int sectors = 32;
    
    std::vector<float> vertices = Geometry::generateSphereVertices(0.2f, stacks, sectors);
    
    REQUIRE(vertices.size() == (stacks + 1) * (sectors + 1) * 3);
    
    for (float v : vertices) {
        REQUIRE(std::isfinite(v));
    }
}

TEST_CASE("generateSphereVertices usa radio por defecto", "[unit][geometry]") {
    std::vector<float> vertices = Geometry::generateSphereVertices();

    REQUIRE(vertices.size() > 0);
    
    float x = vertices[0];
    float y = vertices[1];
    float z = vertices[2];
    float dist = std::sqrt(x * x + y * y + z * z);
    
    REQUIRE(std::abs(dist - app::kSphereRadius) < 0.01f);
}

TEST_CASE("generateSphereIndices retorna indices en numero valido", "[unit][geometry]") {
    const unsigned int stacks = 16;
    const unsigned int sectors = 32;
    
    std::vector<unsigned int> indices = Geometry::generateSphereIndices(stacks, sectors);
    
    REQUIRE(indices.size() % 3 == 0);
    
    unsigned int numVertices = (stacks + 1) * (sectors + 1);
    for (unsigned int idx : indices) {
        REQUIRE(idx < numVertices);
    }
}

TEST_CASE("generateSphereIndices es consistente con generateSphereVertices", "[unit][geometry]") {
    const unsigned int stacks = 8;
    const unsigned int sectors = 12;
    
    std::vector<float> vertices = Geometry::generateSphereVertices(0.2f, stacks, sectors);
    std::vector<unsigned int> indices = Geometry::generateSphereIndices(stacks, sectors);
    
    unsigned int numVertices = vertices.size() / 3;
    
    for (unsigned int idx : indices) {
        REQUIRE(idx < numVertices);
    }
}

TEST_CASE("generateArrowVertices retorna vertices en numero valido", "[unit][geometry]") {
    const unsigned int segments = 16;
    
    std::vector<float> vertices = Geometry::generateArrowVertices(0.8f, 0.02f, 0.2f, 0.05f, segments);
    
    REQUIRE(vertices.size() > 0);
    
    for (float v : vertices) {
        REQUIRE(std::isfinite(v));
    }
}

TEST_CASE("generateArrowVertices usa parametros por defecto", "[unit][geometry]") {
    std::vector<float> vertices = Geometry::generateArrowVertices();
    
    REQUIRE(vertices.size() > 0);
    
    for (float v : vertices) {
        REQUIRE(std::isfinite(v));
    }
}

TEST_CASE("generateArrowIndices retorna indices en numero valido", "[unit][geometry]") {
    const unsigned int segments = 16;
    
    std::vector<unsigned int> indices = Geometry::generateArrowIndices(segments);
    
    REQUIRE(indices.size() % 3 == 0);
    
    std::vector<float> vertices = Geometry::generateArrowVertices(0.8f, 0.02f, 0.2f, 0.05f, segments);
    unsigned int numVertices = vertices.size() / 3;
    
    for (unsigned int idx : indices) {
        REQUIRE(idx < numVertices);
    }
}

TEST_CASE("generateArrowIndices es consistente con generateArrowVertices", "[unit][geometry]") {
    const unsigned int segments = 8;
    
    std::vector<float> vertices = Geometry::generateArrowVertices(0.8f, 0.02f, 0.2f, 0.05f, segments);
    std::vector<unsigned int> indices = Geometry::generateArrowIndices(segments);
    
    unsigned int numVertices = vertices.size() / 3;
    
    for (unsigned int idx : indices) {
        REQUIRE(idx < numVertices);
    }
}

TEST_CASE("generateSphereVertices con parametros personalizados", "[unit][geometry]") {
    const float radius = 1.0f;
    const unsigned int stacks = 4;
    const unsigned int sectors = 6;
    
    std::vector<float> vertices = Geometry::generateSphereVertices(radius, stacks, sectors);
    
    REQUIRE(vertices.size() == (stacks + 1) * (sectors + 1) * 3);
    
    float x = vertices[0];
    float y = vertices[1];
    float z = vertices[2];
    float dist = std::sqrt(x * x + y * y + z * z);
    
    REQUIRE(std::abs(dist - radius) < 0.01f);
}

TEST_CASE("generateArrowVertices con parametros personalizados", "[unit][geometry]") {
    const float shaftLength = 1.0f;
    const float shaftRadius = 0.05f;
    const float headLength = 0.3f;
    const float headRadius = 0.1f;
    const unsigned int segments = 8;
    
    std::vector<float> vertices = Geometry::generateArrowVertices(
        shaftLength, shaftRadius, headLength, headRadius, segments);
    
    REQUIRE(vertices.size() > 0);
    
    for (float v : vertices) {
        REQUIRE(std::isfinite(v));
    }
}

TEST_CASE("generateSphereIndices con parametros pequenos", "[unit][geometry]") {
    const unsigned int stacks = 2;
    const unsigned int sectors = 3;
    
    std::vector<unsigned int> indices = Geometry::generateSphereIndices(stacks, sectors);
    
    REQUIRE(indices.size() % 3 == 0);
    
    REQUIRE(indices.size() > 0);
}

TEST_CASE("generateArrowIndices con parametros pequenos", "[unit][geometry]") {
    const unsigned int segments = 3;
    
    std::vector<unsigned int> indices = Geometry::generateArrowIndices(segments);
    
    REQUIRE(indices.size() % 3 == 0);
    
    REQUIRE(indices.size() > 0);
}