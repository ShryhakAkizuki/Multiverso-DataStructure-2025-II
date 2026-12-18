cmake_minimum_required(VERSION 3.23)
project(Multiverso VERSION 1.0.0 LANGUAGES CXX)

# ----- Configuración general -----
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)

# ----- Opción de pruebas -----
option(MULTIVERSO_TESTS "Compilar tests unitarios del nucleo" OFF)

# ----- Fallback CMake >= 4.0 -----
option(MULTIVERSO_ALLOW_CMAKE3 "Permitir politicas CMake < 3.5 (GLAD v0.1.36 con CMake 4+)" OFF)
if(MULTIVERSO_ALLOW_CMAKE3)
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
endif()

include(FetchContent)

# ----- GLFW -----
FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.3.10)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# ----- GLAD -----
FetchContent_Declare(glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG v0.1.36)
FetchContent_MakeAvailable(glad)

# ----- GLM -----
FetchContent_Declare(glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG 1.0.1)
FetchContent_MakeAvailable(glm)

# ----- Dear ImGui -----
FetchContent_Declare(imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.89.8)
FetchContent_MakeAvailable(imgui)

find_package(OpenGL REQUIRED)

# ----- Biblioteca núcleo (testeable sin main/ventana) -----
add_library(multiverso_core STATIC
    src/core/Arcane.cpp
    src/core/Arrow.cpp
    src/graphics/Geometry.cpp
    src/graphics/Renderer.cpp
    src/graphics/ShaderManager.cpp
    src/ui/GUI.cpp
    src/utils/Camera.cpp)
target_include_directories(multiverso_core PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends)
target_sources(multiverso_core PRIVATE
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)
target_link_libraries(multiverso_core PUBLIC OpenGL::GL glfw glad glm::glm)

# ----- Ejecutable -----
add_executable(Multiverso src/main.cpp)
target_link_libraries(Multiverso PRIVATE multiverso_core)

# ----- Advertencias y encoding -----
if(MSVC)
    target_compile_options(multiverso_core PRIVATE /utf-8 /W4)
    target_compile_options(Multiverso          PRIVATE /utf-8 /W4)
    
    target_link_options(Multiverso PRIVATE $<$<CONFIG:Release>:/DEBUG:NONE>)
else()
    target_compile_options(multiverso_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(Multiverso          PRIVATE -Wall -Wextra -Wpedantic)
    
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_link_options(Multiverso PRIVATE -s)
    endif()
endif()

# ----- Tests unitarios del núcleo -----
if(MULTIVERSO_TESTS)
    enable_testing()

    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.7.1
    )
    set(FEATTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(Catch2)

    add_executable(unit_tests
        tests/test_arcane.cpp
        tests/test_core_types.cpp
        tests/test_arrow.cpp
        tests/test_render_data.cpp
        tests/test_gui.cpp
        tests/test_dynamic_array.cpp
        tests/test_math_utils.cpp
        tests/test_camera.cpp
        tests/test_geometry.cpp
    )
    target_include_directories(unit_tests PRIVATE
        ${PROJECT_SOURCE_DIR}/include
        ${glm_SOURCE_DIR}
    )
    target_link_libraries(unit_tests PRIVATE multiverso_core Catch2::Catch2WithMain)

    list(APPEND CMAKE_MODULE_PATH ${Catch2_SOURCE_DIR}/extras)
    include(Catch)
    catch_discover_tests(unit_tests
        DISCOVERY_TIMEOUT 30
        DISCOVERY_MODE PRE_TEST
        PROPERTIES LABELS "unit"
    )
endif()

# ----- Mensaje de estado -----
message(STATUS "Configuración lista: OpenGL + GLFW + GLAD + GLM")
message(STATUS "Ejecutable se generará en: ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
message(STATUS "Tests unitarios: ${MULTIVERSO_TESTS}")