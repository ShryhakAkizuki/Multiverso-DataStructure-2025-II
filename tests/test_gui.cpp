// =====================================================================
// Tests de la cola de acciones de la GUI
//
// Compilacion:
//   cmake -S . -B build -DMULTIVERSO_TESTS=ON
//   cmake --build build
//   ctest --test-dir build --output-on-failure -L unit
// =====================================================================
#include <catch2/catch_test_macros.hpp>

#include "ui/GUI.hpp"

TEST_CASE("GUI: la cola esta vacia al inicio", "[unit][gui][r15][t4.4]") {
    GUI gui;
    REQUIRE_FALSE(gui.hasPendingActions());
}

TEST_CASE("GUI: el vaciado de la cola es idempotente", "[unit][gui][r15][t4.4]") {
    GUI gui;
    gui.drainActions();
    gui.drainActions();
    REQUIRE_FALSE(gui.hasPendingActions());
}

TEST_CASE("GUI: consumeRegenerationParams es nulo sin peticion pendiente", "[unit][gui][r15][t4.4]") {
    GUI gui;
    REQUIRE_FALSE(gui.consumeRegenerationParams().has_value());
}

TEST_CASE("GUI: consumePathFindingRequest es falso sin peticion pendiente", "[unit][gui][r15][t4.4]") {
    GUI gui;
    REQUIRE_FALSE(gui.consumePathFindingRequest());
}

TEST_CASE("GUI: getSelectedNodes devuelve los inputs actuales", "[unit][gui][r15][t4.4]") {
    GUI gui;
    gui.selectedNode1 = 3;
    gui.selectedNode2 = 9;
    const auto [n1, n2] = gui.getSelectedNodes();
    REQUIRE(n1 == 3);
    REQUIRE(n2 == 9);
}