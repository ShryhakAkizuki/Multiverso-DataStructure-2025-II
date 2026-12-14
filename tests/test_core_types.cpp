// =====================================================================
// Tests de tipos base y constantes.
//
// Compilacion:
//   cmake -S . -B build -DMULTIVERSO_TESTS=ON
//   cmake --build build
//   ctest --test-dir build --output-on-failure -L unit
// =====================================================================
#include <catch2/catch_test_macros.hpp>

#include "core/Constants.hpp"
#include "core/Node.hpp"
#include "core/Arrow.hpp"
#include "graphics/Geometry.hpp"

TEST_CASE("Constants: valores centralizados", "[unit][constants][r11]") {
    REQUIRE(app::kSphereRadius   == 0.2f);
    REQUIRE(app::kArrowThickness == 1.0f);
    REQUIRE(app::kFovDegrees     == 45.0f);
    REQUIRE(app::kNearPlane      == 0.1f);
    REQUIRE(app::kFarPlane       == 100.0f);
    REQUIRE(app::kMaxConnections == 6);
}

TEST_CASE("Constants: equivalencia con defaults previos", "[unit][constants][r11]") {
    static_assert(app::kSphereRadius == 0.2f, "kSphereRadius debe seguir siendo 0.2f");
    static_assert(app::kFovDegrees   == 45.0f, "kFovDegrees debe seguir siendo 45.0f");
    static_assert(app::kNearPlane    == 0.1f, "kNearPlane debe seguir siendo 0.1f");
    static_assert(app::kFarPlane     == 100.0f, "kFarPlane debe seguir siendo 100.0f");

    Node n(0, 0, 1, 1);
    Arrow a(&n, &n);

    const auto verts = Geometry::generateSphereVertices();
    REQUIRE(verts.size() == (16 + 1) * (32 + 1) * 3);
}

TEST_CASE("Node: NO_ID es el centinela sin conversion implicita", "[unit][node][r4]") {
    REQUIRE(Node::NO_ID == 0xFFFFFFFFu);

    Node n;
    REQUIRE(n._id    == Node::NO_ID);
    REQUIRE(n._level == Node::NO_ID);

    Node assigned(7, 3, 2, 2);
    REQUIRE(assigned._id == 7u);
    REQUIRE(assigned._level == 3u);
}