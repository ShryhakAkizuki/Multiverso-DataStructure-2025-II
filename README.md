# Multiverso-DataStructure-2025-II

![C++ version](https://img.shields.io/badge/C++-20-blue?logo=c%252B%252B)
![OpenGL version](https://img.shields.io/badge/OpenGL-3.3-5586A4?logo=opengl)
![CMake version](https://img.shields.io/badge/CMake-3.23+-064F8C?logo=cmake)
![Licencia AGPLv3](https://img.shields.io/badge/License-AGPLv3-green?logo=gplv3)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-blueviolet)

Un visualizador interactivo de redes jerárquicas en 3D implementado en C++20 con OpenGL.

## Capturas

| Red por defecto (36 nodos) | Ruta resaltada |
|:---:|:---:|
| ![Red por defecto](docs/screenshots/red-36-nodos.png) | ![Ruta resaltada](docs/screenshots/ruta-resaltada.png) |

| Red grande (1000 nodos) |
|:---:|
| ![Red grande](docs/screenshots/red-1000-nodos.png) |

## Características

- **Visualización 3D interactiva** de grafos jerárquicos con OpenGL 3.3 Core Profile
- **Interfaz de usuario** con Dear ImGui para control de parámetros y búsqueda de rutas
- **Algoritmo de búsqueda de caminos** (BFS) con resaltado visual
- **Cámara orbital** con controles de mouse intuitivos
- **Renderizado instanciado** para eficiencia con múltiples nodos y flechas
- **Determinismo** mediante inyección de semilla en el generador de grafos

## Requisitos

### Windows
- Visual Studio 2022 (Build Tools o superior) con workload "Desktop development with C++"
- CMake 3.23 o superior
- Python 3.x (para GLAD)

### Linux
- GCC 13+ o Clang 16+
- CMake 3.23 o superior
- Python 3.x (para GLAD)
- Dependencias de desarrollo:
  ```bash
  # Ubuntu/Debian
  sudo apt-get install build-essential cmake python3 \
    libgl1-mesa-dev libglu1-mesa-dev \
    libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
  ```

## Compilación

### Windows (PowerShell)
```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DMULTIVERSO_TESTS=ON
cmake --build build -j
```

### Linux
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DMULTIVERSO_TESTS=ON
cmake --build build -j
```

### Ejecutar tests
```bash
ctest --test-dir build --output-on-failure -L unit
```

### Smoke test (Linux con Xvfb)
```bash
xvfb-run -a env LIBGL_ALWAYS_SOFTWARE=1 GALLIUM_DRIVER=llvmpipe \
  ./bin/Multiverso --smoke-test --max-frames 120
```

## Estructura del proyecto

```
Multiverso/
├── include/
│   ├── core/
│   │   ├── Arcane.hpp          # Clase principal de la red
│   │   ├── Arrow.hpp           # Flechas con transformaciones 3D
│   │   ├── Constants.hpp       # Constantes centralizadas
│   │   ├── DynamicArray.hpp    # Contenedor personalizado tipo vector
│   │   └── Node.hpp            # Nodos con conexiones input/output
│   ├── graphics/
│   │   ├── Geometry.hpp        # Generación de mallas 3D
│   │   ├── Renderer.hpp        # Sistema principal de renderizado
│   │   └── ShaderManager.hpp   # Gestión de shaders
│   ├── ui/
│   │   └── GUI.hpp             # Integración con Dear ImGui
│   └── utils/
│       ├── Camera.hpp          # Cámara orbital 3D
│       └── MathUtils.hpp       # Funciones matemáticas
│
├── src/
│   ├── core/
│   │   ├── Arcane.cpp
│   │   └── Arrow.cpp
│   ├── graphics/
│   │   ├── Geometry.cpp
│   │   ├── Renderer.cpp
│   │   └── ShaderManager.cpp
│   ├── ui/
│   │   └── GUI.cpp
│   ├── utils/
│   │   └── Camera.cpp
│   └── main.cpp                # Punto de entrada
│
├── tests/
│   ├── test_arcane.cpp
│   ├── test_arrow.cpp
│   ├── test_camera.cpp
│   ├── test_core_types.cpp
│   ├── test_dynamic_array.cpp
│   ├── test_geometry.cpp
│   ├── test_gui.cpp
│   ├── test_math_utils.cpp
│   └── test_render_data.cpp
│
├── .github/workflows/          # Workflows de CI/CD
├── CMakeLists.txt
├── LICENSE
└── README.md
```

## Tecnologías utilizadas

| Dependencia    | Versión  | Propósito                | FetchContent Automático |
|----------------|----------|--------------------------|-------------------------|
| GLFW           | 3.3.10   | Windowing y input        | ✅                      |
| GLAD           | v0.1.36  | Loader de OpenGL         | ✅                      |
| GLM            | 1.0.1    | Matemáticas 3D           | ✅                      |
| Dear ImGui     | v1.89.8  | Interfaz de usuario      | ✅                      |
| Catch2         | v3.7.1   | Framework de pruebas     | ✅ (opcional)           |

## Controles

| Control                       | Acción                          |
|-------------------------------|---------------------------------|
| Click izquierdo + arrastrar   | Rotar cámara                    |
| Rueda del mouse               | Zoom in/out                     |
| UI: Número de nodos           | Controlar tamaño de red         |
| UI: Nodos iniciales           | Controlar jerarquía inicial     |
| UI: Buscar ruta               | Encontrar camino entre nodos    |

## Arquitectura

El proyecto sigue una arquitectura en capas:

1. **Núcleo (`core/`)**: Lógica de negocio y estructuras de datos (`Arcane`, `Node`, `Arrow`, `DynamicArray`)
2. **Gráficos (`graphics/`)**: Renderizado OpenGL (`Renderer`, `Geometry`, `ShaderManager`)
3. **UI (`ui/`)**: Interfaz de usuario con Dear ImGui (`GUI`)
4. **Utilidades (`utils/`)**: Cámara y funciones matemáticas (`Camera`, `MathUtils`)

Ver [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) para más detalles y decisiones de diseño (ADR).

## Licencia

Este proyecto está licenciado bajo la **GNU Affero General Public License v3.0** - ver el archivo [LICENSE](LICENSE) para más detalles.

## Agradecimientos

- [Dear ImGui](https://github.com/ocornut/imgui) por la interfaz de usuario inmediata
- [GLFW](https://www.glfw.org/) por el windowing y manejo de input
- [GLM](https://github.com/g-truc/glm) por las matemáticas 3D
- [Catch2](https://github.com/catchorg/Catch2) por el framework de pruebas
