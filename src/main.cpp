#include "core/Arcane.hpp"
#include "graphics/Renderer.hpp"
#include "ui/GUI.hpp"
#include "utils/Camera.hpp"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <cstring>
#include <cstdlib>

struct InputState {
    double mouseX = 0.0, mouseY = 0.0;
    double scrollY = 0.0;
    bool mousePressed = false;
};

void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    auto* state = static_cast<InputState*>(glfwGetWindowUserPointer(window));
    if (state) {
        state->mouseX = xpos;
        state->mouseY = ypos;
    }
}

void scrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    auto* state = static_cast<InputState*>(glfwGetWindowUserPointer(window));
    if (state) {
        state->scrollY = yoffset;
    }
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    auto* state = static_cast<InputState*>(glfwGetWindowUserPointer(window));
    if (state && button == GLFW_MOUSE_BUTTON_LEFT) {
        state->mousePressed = (action == GLFW_PRESS);
    }
}

// ---------------------------------------------------------------------
// Parseo de argumentos de línea de comandos para smoke test.
//
//   --smoke-test          : ejecuta un smoke test headless y termina
//   --max-frames N        : número máximo de frames (default: 120)
//
// Convención de salida:
//   - Éxito: imprime "SMOKE_TEST_OK" y retorna 0.
//   - Fallo: imprime "SMOKE_TEST_FAILED" en stderr y retorna 1.
//
// Estructura de argumentos:
//   ./Multiverso [--smoke-test] [--max-frames N]
// ---------------------------------------------------------------------

struct SmokeTestConfig {
    bool enabled = false;
    int maxFrames = 120;
};

[[nodiscard]] SmokeTestConfig parseArgs(int argc, char** argv) {
    SmokeTestConfig cfg;
    for (int i = 1; i < argc; ++i) {
        std::string arg(argv[i]);
        if (arg == "--smoke-test") {
            cfg.enabled = true;
        } else if (arg == "--max-frames" && i + 1 < argc) {
            const char* begin = argv[++i];
            char* end = nullptr;
            const long parsed = std::strtol(begin, &end, 10);
            if (end != begin && *end == '\0' && parsed > 0) {
                cfg.maxFrames = static_cast<int>(parsed);
            }
            if (cfg.maxFrames < 1) cfg.maxFrames = 1;
        }
    }
    return cfg;
}

int main(int argc, char** argv) {
    const SmokeTestConfig smoke = parseArgs(argc, argv);

    // Inicialización GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 8);

    InputState input;

    int windowWidth  = 1920;
    int windowHeight = 1080;
    if (GLFWmonitor* mon = glfwGetPrimaryMonitor()) {
        const GLFWvidmode* mode = glfwGetVideoMode(mon);
        if (mode) {
            windowWidth  = std::min(windowWidth, mode->width);
            windowHeight = std::min(windowHeight, mode->height);
        }
    }

    auto* window = glfwCreateWindow(windowWidth, windowHeight, "Arcane 3D Viewer", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // VSync

    glfwSetWindowUserPointer(window, &input);
    glfwSetCursorPosCallback(window, mouseCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);

    // Inicializar GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD\n";
        glfwTerminate();
        return -1;
    }

    // Viewport inicial + resize
    {
        int fbWidth = 0, fbHeight = 0;
        glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
        glViewport(0, 0, fbWidth, fbHeight);

        glfwSetFramebufferSizeCallback(window, [](GLFWwindow*, int width, int height) {
            if (width > 0 && height > 0) {
                glViewport(0, 0, width, height);
            }
        });
    }

    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;

    // Inicializar componentes
    Renderer renderer;
    GUI gui;
    Camera camera;

    if (!renderer.initialize(window)) {
        std::cerr << "Failed to initialize renderer\n";
        glfwTerminate();
        return -1;
    }

    gui.initialize(window);

    // Crear modelo
    Arcane arcane(36, 2);

    std::cout << "Arcane initialized with " << arcane.getNumNodes() << " nodes" << std::endl;

    // Loop principal
    int frameCount = 0;
    bool smokeTestFailed = false;
    
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        
        // Input handling
        camera.handleMouseMovement(input.mouseX, input.mouseY, input.mousePressed);
        camera.handleScroll(input.scrollY);
        input.scrollY = 0.0;
        
        // Configurar matrices de vista y proyección
        renderer.setViewMatrix(camera.getViewMatrix());
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        renderer.setProjectionMatrix(Renderer::calculateProjection(static_cast<float>(width)/height));
        
        // UI updates
        gui.beginFrame();
        gui.render();
        gui.drainActions();
        
        // Regenerar red si se solicita
        if (auto params = gui.consumeRegenerationParams()) {
            auto [nodeCount, initialNodes] = *params;
            std::cout << "Reconstruyendo con " << nodeCount << " nodos, " << initialNodes << " y nodos iniciales" << std::endl;
            arcane = Arcane(nodeCount, initialNodes);
        }
        
        // Buscar ruta si se solicita
        if (gui.consumePathFindingRequest()) {
            auto [node1, node2] = gui.getSelectedNodes();
            std::cout << "Buscando camino entre " << node1 << " y " << node2 << std::endl;
            auto path = arcane.findPath(node1, node2);
            if (!path.empty()) {
                std::cout << "Camino encontrado con " << path.size() << " nodos" << std::endl;
            } else {
                std::cout << "No se encontró camino" << std::endl;
            }
            arcane.applyPathHighlight(path);
        }
        
        // Render
        renderer.render(arcane);
        
        gui.endFrame();
        glfwSwapBuffers(window);
        
        // Smoke test
        ++frameCount;
        if (smoke.enabled) {
            GLenum glError = glGetError();
            if (glError != GL_NO_ERROR) {
                std::cerr << "SMOKE_TEST_FAILED: OpenGL error " << glError << " en frame " << frameCount << std::endl;
                smokeTestFailed = true;
                break;
            }
            
            if (frameCount >= smoke.maxFrames) {
                std::cout << "SMOKE_TEST_OK: " << frameCount << " frames completados sin errores" << std::endl;
                break;
            }
        }
    }
    
    // Cleanup
    renderer.cleanup();
    gui.cleanup();
    glfwTerminate();
    
    if (smoke.enabled) {
        return smokeTestFailed ? 1 : 0;
    }
    
    return 0;
}