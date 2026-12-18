// =====================================================================
// Tests de los datos de renderizado consumidos por Renderer.
//
// Compilacion:
//   cmake -S . -B build -DMULTIVERSO_TESTS=ON
//   cmake --build build
//   ctest --test-dir build --output-on-failure -L unit
// =====================================================================
#include <cmath>
#include <vector>

#include <catch2/catch_test_macros.hpp>

#include "core/Arcane.hpp"
#include "graphics/Geometry.hpp"

namespace {
constexpr uint32_t SEMILLA = 42u;
constexpr uint32_t NODOS   = 36u;
}

TEST_CASE("El grafo nace marcado como dirty", "[unit][render][t3.3][o3]") {
    Arcane a(NODOS, 2, SEMILLA);
    REQUIRE(a.isDirty());

    a.clearDirty();
    REQUIRE_FALSE(a.isDirty());
}

TEST_CASE("clearDirty es idempotente y no altera los datos", "[unit][render][t3.3][o3]") {
    Arcane a(NODOS, 2, SEMILLA);

    a.clearDirty();
    a.clearDirty();
    REQUIRE_FALSE(a.isDirty());

    std::vector<glm::vec3> pos;
    std::vector<glm::vec3> posBase;
    a.getNodePositions(posBase);

    a.clearDirty();
    a.getNodePositions(pos);

    REQUIRE(pos.size() == posBase.size());
    for (uint32_t i = 0; i < pos.size(); ++i) {
        REQUIRE(pos[i].x == posBase[i].x);
        REQUIRE(pos[i].y == posBase[i].y);
        REQUIRE(pos[i].z == posBase[i].z);
    }
}

TEST_CASE("applyPathHighlight vuelve a marcar el grafo como dirty", "[unit][render][t3.3][o3]") {
    Arcane a(NODOS, 2, SEMILLA);
    a.clearDirty();
    REQUIRE_FALSE(a.isDirty());

    const DynamicArray<const Node*> path = a.findPath(0, 5);
    REQUIRE_FALSE(path.empty());

    a.applyPathHighlight(path);
    REQUIRE(a.isDirty());
}

TEST_CASE("applyPathHighlight con camino invalido igualmente invalida los datos", "[unit][render][t3.3][o3]") {
    Arcane a(NODOS, 2, SEMILLA);
    a.clearDirty();

    const DynamicArray<const Node*> pathVacio;
    a.applyPathHighlight(pathVacio);
    REQUIRE(a.isDirty());
}

TEST_CASE("El move preserva el estado dirty del origen", "[unit][render][t3.3][o3]") {
    Arcane a(NODOS, 2, SEMILLA);
    a.clearDirty();
    REQUIRE_FALSE(a.isDirty());

    Arcane b(std::move(a));
    REQUIRE_FALSE(b.isDirty());

    Arcane c(std::move(b));
    REQUIRE_FALSE(c.isDirty());

    Arcane d(NODOS, 2, SEMILLA);
    REQUIRE(d.isDirty());

    Arcane e(NODOS, 2, SEMILLA);
    e = std::move(d);
    REQUIRE(e.isDirty());
}

TEST_CASE("getNodePositions llena el contenedor reutilizado", "[unit][render][t3.2][o2]") {
    Arcane a(NODOS, 2, SEMILLA);

    std::vector<glm::vec3> pos;
    a.getNodePositions(pos);
    REQUIRE(pos.size() == NODOS);

    const std::size_t capacidadTrasPrimeraLlamada = pos.capacity();

    a.getNodePositions(pos);
    REQUIRE(pos.size() == NODOS);
    REQUIRE(pos.capacity() >= capacidadTrasPrimeraLlamada);
}

TEST_CASE("Los fills descartan el contenido previo del contenedor (caso borde)", "[unit][render][t3.2][o2]") {
    Arcane a(NODOS, 2, SEMILLA);

    std::vector<glm::vec3> pos(a.getNumNodes() + 10u, glm::vec3(9.0f));
    a.getNodePositions(pos);
    REQUIRE(pos.size() == NODOS);
    for (uint32_t i = 0; i < pos.size(); ++i) {
        REQUIRE(pos[i] != glm::vec3(9.0f, 9.0f, 9.0f));
    }

    std::vector<glm::mat4> transforms(5u, glm::mat4(9.0f));
    a.getArrowTransforms(transforms);
    REQUIRE(transforms.size() == a.getNumArrows());
}

TEST_CASE("Los fills son deterministas para una semilla fija", "[unit][render][t3.2][o2]") {
    Arcane a(NODOS, 2, SEMILLA);
    Arcane b(NODOS, 2, SEMILLA);

    std::vector<glm::vec3> posA, posB, colA, colB;
    std::vector<glm::mat4> xfA, xfB;
    std::vector<glm::vec3> colFA, colFB;

    a.getNodePositions(posA);   b.getNodePositions(posB);
    a.getNodeColors(colA);      b.getNodeColors(colB);
    a.getArrowTransforms(xfA);  b.getArrowTransforms(xfB);
    a.getArrowColors(colFA);    b.getArrowColors(colFB);

    REQUIRE(posA.size() == posB.size());
    REQUIRE(colA.size() == colB.size());
    REQUIRE(xfA.size()  == xfB.size());
    REQUIRE(colFA.size() == colFB.size());

    for (size_t i = 0; i < posA.size(); ++i) REQUIRE(posA[i] == posB[i]);
    for (size_t i = 0; i < colA.size(); ++i) REQUIRE(colA[i] == colB[i]);
    for (size_t i = 0; i < xfA.size(); ++i)  REQUIRE(xfA[i]  == xfB[i]);
    for (size_t i = 0; i < colFA.size(); ++i) REQUIRE(colFA[i] == colFB[i]);
}

TEST_CASE("getNodeColors y getArrowTransforms llenan sus contenedores", "[unit][render][t3.2][o2]") {
    Arcane a(NODOS, 2, SEMILLA);

    std::vector<glm::vec3> colores;
    a.getNodeColors(colores);
    REQUIRE(colores.size() == NODOS);
    for (uint32_t i = 0; i < colores.size(); ++i) {
        REQUIRE(std::isfinite(colores[i].x));
        REQUIRE(std::isfinite(colores[i].y));
        REQUIRE(std::isfinite(colores[i].z));
    }

    std::vector<glm::mat4> transforms;
    a.getArrowTransforms(transforms);
    REQUIRE(transforms.size() == a.getNumArrows());
}

TEST_CASE("Los fills por referencia coinciden con las sobrecargas por valor", "[unit][render][t3.2][o2]") {
    Arcane a(NODOS, 2, SEMILLA);

    const DynamicArray<glm::vec3> posValor = a.getNodePositions();
    const DynamicArray<glm::vec3> colValor = a.getNodeColors();
    const DynamicArray<glm::mat4> xfValor  = a.getArrowTransforms();
    const DynamicArray<glm::vec3> colFValor = a.getArrowColors();

    std::vector<glm::vec3> pos;
    std::vector<glm::vec3> col;
    std::vector<glm::mat4> xf;
    std::vector<glm::vec3> colF;

    a.getNodePositions(pos);
    a.getNodeColors(col);
    a.getArrowTransforms(xf);
    a.getArrowColors(colF);

    REQUIRE(pos.size()   == posValor.size());
    REQUIRE(col.size()   == colValor.size());
    REQUIRE(xf.size()    == xfValor.size());
    REQUIRE(colF.size()  == colFValor.size());

    for (uint32_t i = 0; i < pos.size(); ++i) {
        REQUIRE(pos[i].x == posValor[i].x);
        REQUIRE(pos[i].y == posValor[i].y);
        REQUIRE(pos[i].z == posValor[i].z);
        REQUIRE(col[i].x == colValor[i].x);
        REQUIRE(col[i].y == colValor[i].y);
        REQUIRE(col[i].z == colValor[i].z);
    }
    for (uint32_t i = 0; i < xf.size(); ++i) {
        for (uint32_t c = 0; c < 4; ++c) {
            for (uint32_t r = 0; r < 4; ++r) {
                REQUIRE(xf[i][c][r] == xfValor[i][c][r]);
            }
        }
    }
    for (uint32_t i = 0; i < colF.size(); ++i) {
        REQUIRE(colF[i].x == colFValor[i].x);
        REQUIRE(colF[i].y == colFValor[i].y);
        REQUIRE(colF[i].z == colFValor[i].z);
    }
}

TEST_CASE("Los conteos de indices cacheados son estables entre llamadas", "[unit][render][t3.1][o1]") {
    const unsigned int stacks  = 16u;
    const unsigned int sectors = 32u;
    const unsigned int segments = 16u;

    const std::vector<unsigned int> sphereIndices = Geometry::generateSphereIndices();
    const std::vector<unsigned int> sphereAgain   = Geometry::generateSphereIndices();
    REQUIRE(sphereIndices.size() == sphereAgain.size());
    for (size_t i = 0; i < sphereIndices.size(); ++i) {
        REQUIRE(sphereIndices[i] == sphereAgain[i]);
    }

    const std::vector<unsigned int> arrowIndices = Geometry::generateArrowIndices();
    const std::vector<unsigned int> arrowAgain   = Geometry::generateArrowIndices();
    REQUIRE(arrowIndices.size() == arrowAgain.size());
    for (size_t i = 0; i < arrowIndices.size(); ++i) {
        REQUIRE(arrowIndices[i] == arrowAgain[i]);
    }

    REQUIRE(sphereIndices.size() == ((stacks - 2u) * sectors * 6u) + (2u * sectors * 3u));
    REQUIRE(arrowIndices.size() == (segments * 6u + segments * 3u));

    const unsigned int sphereVertexCount = (stacks + 1u) * (sectors + 1u);
    for (unsigned int idx : sphereIndices) REQUIRE(idx < sphereVertexCount);

    const unsigned int arrowVertexCount = (segments + 1u) * 3u + 1u;
    for (unsigned int idx : arrowIndices) REQUIRE(idx < arrowVertexCount);
}