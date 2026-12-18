# Arquitectura del Proyecto

## Visión General

Multiverso-DataStructure-2025-II es un visualizador interactivo de redes jerárquicas en 3D implementado en C++20 con OpenGL. El proyecto sigue una arquitectura en capas que separa claramente la lógica de negocio, el renderizado, la interfaz de usuario y las utilidades.

## Diagrama de Arquitectura

```mermaid
graph TB
    subgraph "Capa de Presentación"
        GUI[GUI - Dear ImGui]
        Main[main.cpp - Punto de entrada]
    end
    
    subgraph "Capa de Renderizado"
        Renderer[Renderer - OpenGL]
        Geometry[Geometry - Mallas 3D]
        ShaderManager[ShaderManager - Shaders]
    end
    
    subgraph "Capa de Núcleo"
        Arcane[Arcane - Grafo principal]
        Node[Node - Nodos del grafo]
        Arrow[Arrow - Flechas dirigidas]
        DynamicArray[DynamicArray - Contenedor]
    end
    
    subgraph "Capa de Utilidades"
        Camera[Camera - Cámara orbital]
        MathUtils[MathUtils - Funciones matemáticas]
        Constants[Constants - Constantes]
    end
    
    Main --> GUI
    Main --> Renderer
    Main --> Camera
    Main --> Arcane
    
    GUI --> Arcane
    Renderer --> Geometry
    Renderer --> ShaderManager
    Renderer --> Arcane
    
    Arcane --> Node
    Arcane --> Arrow
    Arcane --> DynamicArray
    
    Camera --> MathUtils
    Arcane --> Constants
```

## Capas

### 1. Capa de Núcleo (`core/`)

**Responsabilidad**: Lógica de negocio y estructuras de datos del grafo.

- **`Arcane`**: Clase principal que gestiona el grafo jerárquico. Contiene los nodos, las flechas y los algoritmos de búsqueda de caminos.
- **`Node`**: Representa un nodo del grafo con conexiones de entrada y salida.
- **`Arrow`**: Representa una flecha dirigida entre dos nodos, con transformaciones 3D.
- **`DynamicArray`**: Contenedor personalizado tipo `std::vector` implementado desde cero (pieza didáctica).
- **`Constants`**: Constantes centralizadas (radio de esfera, FOV, planos de recorte, etc.).

**Principios de diseño**:
- **Determinismo**: El generador de grafos acepta una semilla para reproducibilidad.
- **Inmutabilidad de datos**: Los datos del grafo solo se modifican en puntos controlados (`build()`, `applyPathHighlight()`).
- **Dirty-flag**: Mecanismo para evitar subidas innecesarias a la GPU.

### 2. Capa de Renderizado (`graphics/`)

**Responsabilidad**: Renderizado OpenGL 3.3 Core Profile.

- **`Renderer`**: Sistema principal de renderizado. Gestiona buffers, shaders y el bucle de render.
- **`Geometry`**: Generación de mallas 3D (esferas y flechas).
- **`ShaderManager`**: Gestión de shaders GLSL (compilación, enlazado, uniforms).

**Principios de diseño**:
- **Renderizado instanciado**: Uso de `glDrawArraysInstanced` para eficiencia con múltiples nodos/flechas.
- **Buffers persistentes**: Los buffers de instancia se reutilizan entre frames (evita allocs por frame).
- **Cache de índices**: Los índices de malla se cachean en `setup*Buffers()` (no se regeneran por frame).
- **Viewport dinámico**: Actualización del viewport al redimensionar la ventana.

### 3. Capa de UI (`ui/`)

**Responsabilidad**: Interfaz de usuario con Dear ImGui.

- **`GUI`**: Integración con Dear ImGui. Gestiona controles de red y búsqueda de rutas.

**Principios de diseño**:
- **Cola de acciones**: Los botones encolan acciones (`pendingActions`) que se drenan una vez por frame.
- **Semántica de consumo**: Los getters de petición (`consumeRegenerationParams()`, `consumePathFindingRequest()`) leen y limpian el flag.

### 4. Capa de Utilidades (`utils/`)

**Responsabilidad**: Funcionalidades de soporte.

- **`Camera`**: Cámara orbital 3D con controles de mouse.
- **`MathUtils`**: Funciones matemáticas (conversión HSV a RGB, conceptos C++20).

## Flujo de Datos

1. **Inicialización**:
   - `main.cpp` crea una ventana GLFW y contexto OpenGL.
   - `Renderer` inicializa buffers, shaders y geometría.
   - `Arcane` genera el grafo jerárquico (nodos, flechas, posiciones, colores).

2. **Bucle principal**:
   - `glfwPollEvents()` procesa eventos de entrada.
   - `Camera` actualiza la vista según el input del mouse.
   - `GUI` renderiza la interfaz y encola acciones (botones).
   - `Arcane` busca caminos si se solicita.
   - `Renderer` renderiza el grafo (solo actualiza buffers si `arcane.isDirty()`).

3. **Renderizado**:
   - `Renderer` sube los datos de instancia a la GPU (posiciones, colores, transformaciones).
   - Se ejecuta un draw call instanciado para nodos (esferas) y otro para flechas.
   - Los shaders aplican las transformaciones de vista y proyección.

## Pruebas

- **Unit tests**: Catch2 cubre el núcleo (`Arcane`, `Arrow`, `DynamicArray`), utilidades (`Camera`, `MathUtils`) y geometría.
- **Smoke test**: `--smoke-test --max-frames N` ejecuta un loop headless y verifica que no hay errores OpenGL.
- **CI**: GitHub Actions ejecuta tests y smoke test en Linux (Xvfb) y Windows.

## Referencias

- [OpenGL 3.3 Core Profile](https://www.khronos.org/registry/OpenGL/specs/gl/glspec33.core.pdf)
- [Dear ImGui](https://github.com/ocornut/imgui)
- [GLFW](https://www.glfw.org/documentation.html)
- [GLM](https://github.com/g-truc/glm)
- [Catch2](https://github.com/catchorg/Catch2)