#pragma once
#include "imgui.h"
#include <GLFW/glfw3.h>
#include <cstdint>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

class GUI {
public:
    using Action = std::function<void()>;

    void initialize(GLFWwindow* window);
    void beginFrame();
    void render();
    void endFrame();
    void cleanup();

    void drainActions();
    [[nodiscard]] bool hasPendingActions() const noexcept { return !pendingActions.empty(); }

    [[nodiscard]] std::pair<int, int> getSelectedNodes() noexcept {
        return {selectedNode1, selectedNode2};
    }
    [[nodiscard]] std::optional<std::pair<int, int>> consumeRegenerationParams() noexcept {
        if (!regenerateRequested)
            return std::nullopt;
        regenerateRequested = false;
        return {{newNodeCount, newInitialNodes}};
    }
    [[nodiscard]] bool consumePathFindingRequest() noexcept {
        if (!pathFindingRequested)
            return false;
        pathFindingRequested = false;
        return true;
    }

    int  selectedNode1   = 0;
    int  selectedNode2   = 1;
    int  newNodeCount    = 36;
    int  newInitialNodes = 2;

private:
    std::vector<Action> pendingActions;
    bool regenerateRequested  = false;
    bool pathFindingRequested = false;

    void renderNetworkControls();
    void renderPathFindingControls();
};