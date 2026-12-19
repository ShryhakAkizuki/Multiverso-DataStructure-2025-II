#pragma once
#include "Node.hpp"
#include "Arrow.hpp"
#include "DynamicArray.hpp"

#include <random>
#include <cstdint>
#include <memory>
#include <vector>

#include <glm/glm.hpp>           // Para glm::vec3, glm::mat4
#include <glm/gtc/constants.hpp> // Para constantes matemáticas

class Arcane {
private:
    // ----- Atributos -----
    DynamicArray<Node> _nodos;
    DynamicArray<Arrow> _flechas;
    uint32_t _niveles = 0;
    std::mt19937 _gen;

    bool _dirty = true;

public:
    Arcane();
    Arcane(uint32_t numNodos, uint32_t nodosIniciales);
    Arcane(uint32_t numNodos, uint32_t nodosIniciales, uint32_t seed);
    Arcane(Arcane&& other) noexcept;

    // ----- Destructor -----
    ~Arcane() = default;

    // ----- Operadores -----
    Arcane(const Arcane&)            = delete;
    Arcane& operator=(const Arcane&) = delete;
    Arcane& operator=(Arcane&& other) noexcept;

    // ----- Metodos -----

    // Retorno
    uint32_t getNumLevels() const noexcept { return _niveles + 1; }
    uint32_t getNumNodes() const noexcept { return _nodos.size(); }
    uint32_t getNumArrows() const noexcept { return _flechas.size(); }

    // Algoritmos
    DynamicArray<const Node*> findPath(uint32_t idOrigen, uint32_t idDestino) const;
    void applyPathHighlight(const DynamicArray<const Node*>& path,
                            glm::vec3 highlightColor = glm::vec3(1.0f));

    // ----- Estado de datos para renderizado -----
    bool isDirty() const noexcept { return _dirty; }
    void clearDirty() noexcept { _dirty = false; }

    // Datos para renderizado
    void getNodePositions   (std::vector<glm::vec3>& out) const;
    void getNodeColors      (std::vector<glm::vec3>& out) const;
    void getArrowTransforms (std::vector<glm::mat4>& out) const;
    void getArrowColors     (std::vector<glm::vec3>& out) const;

    // Sobrecargas de conveniencia que conservan la API anterior
    [[nodiscard]] DynamicArray<glm::vec3> getNodePositions() const;
    [[nodiscard]] DynamicArray<glm::vec3> getNodeColors() const;
    [[nodiscard]] DynamicArray<glm::mat4> getArrowTransforms() const;
    [[nodiscard]] DynamicArray<glm::vec3> getArrowColors() const;

private:

    // ----- Metodos -----
    void build(uint32_t reserved, uint32_t nodosIniciales);
    void initializeNodes(uint32_t totalNodes, uint32_t nodosIniciales);
    bool safeConnection(Node* origen, Node* destino);
    bool forcedConnection(Node* origen, Node* destino);

    // Generacion de conexiones 
    void groupNodesByLevel(DynamicArray<DynamicArray<Node*>>& nodesByLevel);
    void connectPlannedPhase(DynamicArray<DynamicArray<Node*>>& nodesByLevel);
    void guaranteeMinConnectivity(DynamicArray<DynamicArray<Node*>>& nodesByLevel);
    void reinforceLastLevel(DynamicArray<DynamicArray<Node*>>& nodesByLevel);
    uint32_t pickTargetLevel(uint32_t level, std::mt19937& gen) const;
    Node* pickTargetNode(const DynamicArray<Node*>& candidates, std::mt19937& gen) const;

    void connectNodes();
    void assign3DPositions();
    void assignLevelColors();
    void generateArrows();
    void assignArrowColors();
    void updateAllArrows();
};