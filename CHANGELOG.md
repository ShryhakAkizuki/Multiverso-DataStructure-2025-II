# Changelog

Todos los cambios notables de este proyecto se documentarán en este archivo.

El formato está basado en [Keep a Changelog](https://keepachangelog.com/es-ES/1.0.0/),
y este proyecto adhiere a [Semantic Versioning](https://semver.org/lang/es/).

## [1.0.1] - 2026-12-18

### Added
- Smoke test headless (`--smoke-test --max-frames N`) para verificación E2E.
- Workflows de CI/CD (GitHub Actions): ci, lint, coverage, e2e, release.
- Documentación completa: README, ARCHITECTURE, CHANGELOG.
- Tests unitarios para `DynamicArray`, `MathUtils`, `Camera` y `Geometry`.

### Changed
- Actualizado README con instrucciones de compilación, estructura y controles.
- CMakeLists.txt: añadido bloque de tests con Catch2.
- `main.cpp`: parseo de argumentos de línea de comandos.

### Removed
- Eliminada la sección de contribución del proyecto (CONTRIBUTING.md, CODE_OF_CONDUCT.md,
  plantillas de issues y PR): el proyecto es un experimento personal de visualización
  y no está pensado para contribuciones externas. Los workflows de CI se conservan.
- README: añadida sección "Capturas" con galería de imágenes (pendiente de subir los
  PNG a docs/screenshots/) y nota de que no se aceptan contribuciones externas.

### Fixed
- Corregidos includes que no resolvían en `ShaderManager`, `Geometry`, `GUI` y `Camera` (P-1).
- Actualizado GLM a 1.0.1 para compatibilidad con GCC 13+/Clang 16+ (P-2).
- Corregida orientación de flecha antiparalela a +Y (R-10).

## [1.0.0] - 2026-12-18

### Added
- Visualizador interactivo de redes jerárquicas en 3D con OpenGL 3.3 Core Profile.
- Interfaz de usuario con Dear ImGui para control de parámetros y búsqueda de rutas.
- Algoritmo de búsqueda de caminos (BFS) con resaltado visual.
- Cámara orbital con controles de mouse.
- Renderizado instanciado para eficiencia con múltiples nodos y flechas.
- Sistema de pruebas unitarias con Catch2.
- Constantes centralizadas en `Constants.hpp` (R-11).
- Inyección de semilla en el generador de grafos para determinismo (T-2.1).
- Dirty-flag para evitar subidas innecesarias a la GPU (O-3).
- Viewport dinámico al redimensionar la ventana (P-7).

### Changed
- Refactorizado `Arcane::connectNodes()` en fases (R-2).
- Extraído `Arcane::build()` para eliminar duplicación de constructores (R-1).
- Desacoplado `initializeNodes()` de `capacity()` (R-3).
- Renombrado `highlightPath` a `applyPathHighlight` (R-6).
- Eliminado `InputHandler.hpp` (código muerto) (R-7).
- Limpiado `GUI::render()` de parámetro muerto (R-8).
- Eliminado estado global de input (R-13).
- Implementada cola de acciones en GUI (R-15).
- Actualizado CMake a versión mínima 3.23 (P-5).
- Añadido `.gitattributes` para normalización de EOL (P-4).
- Marcado `Arcane` como move-only (R-5).
- Usado `NO_ID` como centinela en `Node` (R-4).

### Fixed
- Corregido viewport que no se actualizaba al redimensionar la ventana (P-7).
- Corregidos warnings de compilación en MSVC y GCC/Clang.
- Corregido bug de flecha antiparalela a +Y (R-10).

### Removed
- Eliminado `MathUtils::randomRange` y `MathUtils::distributeOnSphere` (R-9).
- Eliminado `InputHandler.hpp` (R-7).
- Eliminado código muerto en `GUI::render()`.

## [0.1.0] - 2025-XX-XX

### Added
- Versión inicial del visualizador 3D.
- Implementación básica de `Arcane`, `Node` y `Arrow`.
- Renderizado con OpenGL y GLFW.
- Interfaz de usuario con Dear ImGui.

---

**Tipos de cambios**:
- `Added`: para nuevas funcionalidades.
- `Changed`: para cambios en funcionalidades existentes.
- `Deprecated`: para funcionalidades que pronto se eliminarán.
- `Removed`: para funcionalidades eliminadas.
- `Fixed`: para corrección de bugs.
- `Security`: para vulnerabilidades corregidas.