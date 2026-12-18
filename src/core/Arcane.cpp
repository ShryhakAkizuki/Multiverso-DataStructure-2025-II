#include "core/Arcane.hpp"
#include "core/Constants.hpp"
#include "utils/MathUtils.hpp"

#include <iostream>
#include <algorithm>

#include <glm/gtc/matrix_transform.hpp> // Para glm::translate(), glm::rotate(), glm::scale() y glm::half_pi()

void Arcane::build(uint32_t reserved, uint32_t nodosIniciales) {
    _nodos.reserve(reserved);
    initializeNodes(reserved, nodosIniciales);
    connectNodes();
    assign3DPositions();
    assignLevelColors();
    generateArrows();
    assignArrowColors();
    _dirty = true;
}

Arcane::Arcane() : _gen(std::random_device{}()) {
    build(36, 2);
}

Arcane::Arcane(uint32_t numNodosParam, uint32_t nodosIniciales) : _gen(std::random_device{}()) {
    build(std::max(36u, numNodosParam), nodosIniciales);
}

Arcane::Arcane(uint32_t numNodosParam, uint32_t nodosIniciales, uint32_t seed) : _gen(seed) {
    build(std::max(36u, numNodosParam), nodosIniciales);
}

Arcane::Arcane(Arcane&& other) noexcept
: _nodos(std::move(other._nodos)), _flechas(std::move(other._flechas)),
_niveles(other._niveles), _gen(other._gen), _dirty(other._dirty) {
    other._niveles = 0;
}

Arcane& Arcane::operator=(Arcane&& other) noexcept {
    if (this != &other) {
        _nodos = std::move(other._nodos);
        _flechas = std::move(other._flechas);
        _niveles = other._niveles;
        _gen = other._gen;
        _dirty = other._dirty;
        other._niveles = 0;
    }
    return *this;
}

// ----- API de relleno -----

void Arcane::getNodePositions(std::vector<glm::vec3>& out) const {
    out.clear();
    out.reserve(_nodos.size());
    for (uint32_t i = 0; i < _nodos.size(); ++i) {
        out.push_back(_nodos[i]._posicion);
    }
}

void Arcane::getNodeColors(std::vector<glm::vec3>& out) const {
    out.clear();
    out.reserve(_nodos.size());
    for (uint32_t i = 0; i < _nodos.size(); ++i) {
        out.push_back(_nodos[i]._color);
    }
}

void Arcane::getArrowTransforms(std::vector<glm::mat4>& out) const {
    out.clear();
    out.reserve(_flechas.size());
    for (uint32_t i = 0; i < _flechas.size(); ++i) {
        out.push_back(_flechas[i]._transform);
    }
}

void Arcane::getArrowColors(std::vector<glm::vec3>& out) const {
    out.clear();
    out.reserve(_flechas.size());
    for (uint32_t i = 0; i < _flechas.size(); ++i) {
        out.push_back(_flechas[i]._color);
    }
}

DynamicArray<glm::vec3> Arcane::getNodePositions() const {
    DynamicArray<glm::vec3> positions;
    std::vector<glm::vec3> buffer;
    getNodePositions(buffer);
    positions.reserve(_nodos.size());
    for (uint32_t i = 0; i < _nodos.size(); ++i) positions.push_back(buffer[i]);
    return positions;
}

DynamicArray<glm::vec3> Arcane::getNodeColors() const {
    DynamicArray<glm::vec3> colors;
    std::vector<glm::vec3> buffer;
    getNodeColors(buffer);
    colors.reserve(_nodos.size());
    for (uint32_t i = 0; i < _nodos.size(); ++i) colors.push_back(buffer[i]);
    return colors;
}

DynamicArray<glm::mat4> Arcane::getArrowTransforms() const {
    DynamicArray<glm::mat4> transforms;
    std::vector<glm::mat4> buffer;
    getArrowTransforms(buffer);
    transforms.reserve(_flechas.size());
    for (uint32_t i = 0; i < _flechas.size(); ++i) transforms.push_back(buffer[i]);
    return transforms;
}

DynamicArray<glm::vec3> Arcane::getArrowColors() const {
    DynamicArray<glm::vec3> colors;
    std::vector<glm::vec3> buffer;
    getArrowColors(buffer);
    colors.reserve(_flechas.size());
    for (uint32_t i = 0; i < _flechas.size(); ++i) colors.push_back(buffer[i]);
    return colors;
}

void Arcane::initializeNodes(uint32_t totalNodes, uint32_t nodosIniciales) {
    if (nodosIniciales < 2) nodosIniciales = 2;

    _niveles = 0;
    _nodos.clear();

    uint32_t levelSize  = nodosIniciales;
    uint32_t levelStart = levelSize;

    std::uniform_int_distribution<uint32_t> distConn(2, app::kMaxConnections);

    // ----- ASIGNAR NIVELES A LOS NODOS -----
    for (uint32_t i = 0; i < totalNodes; ++i) {
        uint32_t nivel = _niveles;

        if (i >= levelStart - 1 && i < totalNodes - 1) {
            ++_niveles;
            levelSize  *= 2;
            levelStart += levelSize;
        }

        uint32_t conexiones = distConn(_gen);
        uint32_t maxIn = std::max<uint32_t>(1, conexiones - 1);
        std::uniform_int_distribution<uint32_t> distInputs(1, maxIn);
        uint32_t inputs  = distInputs(_gen);
        uint32_t outputs = conexiones - inputs;

        _nodos.push_back(Node(i, nivel,
                              static_cast<uint8_t>(outputs),
                              static_cast<uint8_t>(inputs)));
    }
}

bool Arcane::safeConnection(Node* origen, Node* destino) {
    if (!origen || !destino || origen == destino) return false;
        
    for (uint32_t i = 0; i < origen->_output.size(); ++i) {
        if (origen->_output[i] == destino) return false;
    }
    
    for (uint32_t i = 0; i < destino->_output.size(); ++i) {
        if (destino->_output[i] == origen) return false;
    }
        
    if (origen->_output.full() || destino->_input.full()) {
        return false;
    }
    
    origen->_output.push_back(destino);
    destino->_input.push_back(origen);

    return true;
}

bool Arcane::forcedConnection(Node* origen, Node* destino) {
    if (!origen || !destino || origen == destino) return false;

    const uint8_t MAX_CONN = app::kMaxConnections;

    if (origen->_conexiones < MAX_CONN && origen->_output.full()) {
        uint32_t nuevaCapacidad = origen->_output.capacity() + 1;
        origen->_output.reserve(nuevaCapacidad);
        origen->_conexiones = static_cast<uint8_t>(nuevaCapacidad);
    }

    if (destino->_conexiones < MAX_CONN && destino->_input.full()) {
        uint32_t nuevaCapacidad = destino->_input.capacity() + 1;
        destino->_input.reserve(nuevaCapacidad);
        destino->_conexiones = static_cast<uint8_t>(nuevaCapacidad);
    }

    return safeConnection(origen, destino);
}

uint32_t Arcane::pickTargetLevel(uint32_t level, std::mt19937& gen) const {
    std::uniform_real_distribution<float> prob(0.0f, 1.0f);
    const float p = prob(gen);

    uint32_t target = level;
    if (level == 0) {
        target = (p < 0.333f) ? level : level + 1;
    } else if (level == _niveles) {
        target = level - 1;
    } else {
        if (p < 0.25f)      target = level - 1;
        else if (p < 0.75f) target = level;
        else                target = level + 1;
    }

    if (target > _niveles) target = _niveles;
    return target;
}

Node* Arcane::pickTargetNode(const DynamicArray<Node*>& candidates, std::mt19937& gen) const {
    if (candidates.empty()) return nullptr;

    std::uniform_int_distribution<uint32_t> pick(0, candidates.size() - 1);
    return candidates[pick(gen)];
}

void Arcane::groupNodesByLevel(DynamicArray<DynamicArray<Node*>>& nodesByLevel) {
    for (uint32_t lvl = 0; lvl <= _niveles; ++lvl) {
        nodesByLevel.push_back(DynamicArray<Node*>());
    }

    for (uint32_t i = 0; i < _nodos.size(); ++i) {
        Node& node = _nodos[i];
        if (node._level <= _niveles) {
            nodesByLevel[node._level].push_back(&node);
        }
    }
}

void Arcane::connectPlannedPhase(DynamicArray<DynamicArray<Node*>>& nodesByLevel) {
    const uint32_t MAX_ATTEMPTS = 8;
    const uint32_t MAX_FORCED_TRIES = 4;

    for (uint32_t i = 0; i < _nodos.size(); ++i) {
        Node& current = _nodos[i];
        const uint32_t level = current._level;

        const uint32_t wantedOutputs = current._output.capacity();

        for (uint32_t c = 0; c < wantedOutputs; ++c) {
            bool connected = false;
            for (uint32_t attempts = 0; !connected && attempts < MAX_ATTEMPTS; ++attempts) {
                const uint32_t targetLevel = pickTargetLevel(level, _gen);
                Node* target = pickTargetNode(nodesByLevel[targetLevel], _gen);
                if (!target || target == &current) continue;

                bool targetPointsToCurrent = false;
                for (uint32_t k = 0; k < target->_output.size(); ++k) {
                    if (target->_output[k] == &current) {
                        targetPointsToCurrent = true;
                        break;
                    }
                }
                if (targetPointsToCurrent) continue;

                connected = safeConnection(&current, target);
            }

            if (connected) continue;

            bool forced = false;
            for (uint32_t tries = 0; tries < MAX_FORCED_TRIES && !forced; ++tries) {
                const uint32_t targetLevel = pickTargetLevel(level, _gen);
                Node* target = pickTargetNode(nodesByLevel[targetLevel], _gen);
                if (!target || target == &current) continue;

                forced = forcedConnection(&current, target);
            }

            if (!forced) {
                for (uint32_t j = 0; j < _nodos.size() && !forced; ++j) {
                    if (&_nodos[j] == &current) continue;
                    forced = forcedConnection(&current, &_nodos[j]);
                }
            }
        }
    }
}

void Arcane::guaranteeMinConnectivity(DynamicArray<DynamicArray<Node*>>& nodesByLevel) {
    for (uint32_t i = 0; i < _nodos.size(); ++i) {
        Node& node = _nodos[i];

        if (node._output.empty()) {
            bool connected = false;

            int preferredLevels[3] = {
                static_cast<int>(node._level) + 1,
                static_cast<int>(node._level),
                static_cast<int>(node._level) - 1
            };

            for (int pi = 0; pi < 3 && !connected; ++pi) {
                const int lvl = preferredLevels[pi];
                if (lvl < 0 || lvl > static_cast<int>(_niveles)) continue;

                DynamicArray<Node*>& targetNodes = nodesByLevel[lvl];
                for (uint32_t t = 0; t < targetNodes.size() && !connected; ++t) {
                    Node* target = targetNodes[t];
                    if (target == &node) continue;
                    connected = forcedConnection(&node, target);
                }
            }

            for (uint32_t j = 0; j < _nodos.size() && !connected; ++j) {
                if (&_nodos[j] == &node) continue;
                connected = forcedConnection(&node, &_nodos[j]);
            }
        }

        if (node._input.empty()) {
            bool connected = false;

            int preferredLevels[3] = {
                static_cast<int>(node._level) - 1,
                static_cast<int>(node._level),
                static_cast<int>(node._level) + 1
            };

            for (int pi = 0; pi < 3 && !connected; ++pi) {
                const int lvl = preferredLevels[pi];
                if (lvl < 0 || lvl > static_cast<int>(_niveles)) continue;

                DynamicArray<Node*>& sourceNodes = nodesByLevel[lvl];
                for (uint32_t t = 0; t < sourceNodes.size() && !connected; ++t) {
                    Node* source = sourceNodes[t];
                    if (source == &node) continue;
                    connected = forcedConnection(source, &node);
                }
            }

            for (uint32_t j = 0; j < _nodos.size() && !connected; ++j) {
                if (&_nodos[j] == &node) continue;
                connected = forcedConnection(&_nodos[j], &node);
            }
        }
    }
}

void Arcane::reinforceLastLevel(DynamicArray<DynamicArray<Node*>>& nodesByLevel) {
    if (_niveles == 0) return;

    DynamicArray<Node*>& sourceNodes = nodesByLevel[_niveles - 1];
    DynamicArray<Node*>& targetNodes = nodesByLevel[_niveles];

    for (uint32_t j = 0; j < targetNodes.size(); ++j) {
        Node* target = targetNodes[j];
        if (!target) continue;
        if (!target->_input.empty()) continue;

        bool connected = false;

        for (uint32_t k = 0; k < sourceNodes.size() && !connected; ++k) {
            Node* source = sourceNodes[k];
            if (source == target) continue;
            connected = forcedConnection(source, target);
        }

        for (uint32_t x = 0; x < _nodos.size() && !connected; ++x) {
            Node* source = &_nodos[x];
            if (source == target) continue;
            connected = forcedConnection(source, target);
        }
    }
}

void Arcane::connectNodes() {
    DynamicArray<DynamicArray<Node*>> nodesByLevel(_niveles + 1);
    groupNodesByLevel(nodesByLevel);

    connectPlannedPhase(nodesByLevel);
    guaranteeMinConnectivity(nodesByLevel);
    reinforceLastLevel(nodesByLevel);
}

void Arcane::assign3DPositions() {
    DynamicArray<DynamicArray<Node*>> nodesByLevel(_niveles + 1);
    groupNodesByLevel(nodesByLevel);

    for (uint32_t level = 0; level <= _niveles; ++level) {
        DynamicArray<Node*>& levelNodes = nodesByLevel[level];

        if (levelNodes.empty()) continue;

        float radius = static_cast<float>((level + 1) * (level + 1));

        for (uint32_t i = 0; i < levelNodes.size(); ++i) {
            Node* node = levelNodes[i];

            const float goldenAngle = glm::pi<float>() * (3.0f - std::sqrt(5.0f));
    
            float offset = 2.0f / static_cast<float>(levelNodes.size());
            float y = (static_cast<float>(i) * offset - 1.0f) + (offset / 2.0f);
            y = std::clamp(y, -1.0f, 1.0f);

            float horizontalRadius = std::sqrt(std::max(0.0f, 1.0f - y * y));
            float phi = static_cast<float>(i) * goldenAngle;
            
            float x = horizontalRadius * std::cos(phi);
            float z = horizontalRadius * std::sin(phi);

            node->_posicion = glm::vec3(x, y, z) * radius;      
        }
    }
}

void Arcane::assignLevelColors() {
    for (Node& node : _nodos) {
        node._color = MathUtils::levelToColor(  static_cast<float>(node._level), 
                                                static_cast<float>(_niveles));
    }
}

void Arcane::generateArrows() {
    uint32_t totalArrows = 0;
    for (const Node& node : _nodos) {
        totalArrows += node._output.size();
    }

    _flechas.clear();
    _flechas.reserve(totalArrows);

    for (Node& originNode : _nodos) {
        for (Node* targetNode : originNode._output) {
            if (targetNode != nullptr) {
                _flechas.push_back(Arrow(&originNode, targetNode));
            }
        }
    }

    updateAllArrows();
}

void Arcane::updateAllArrows() {
    for (Arrow& arrow : _flechas) {
        arrow.updateTransform();
    }
}

void Arcane::assignArrowColors() {
    const float oscuridad = 0.7f;
    for (auto& arrow : _flechas) {
        if (arrow._origen) {
            arrow._color = arrow._origen->_color * oscuridad;
        }
    }
}

DynamicArray<const Node*> Arcane::findPath(uint32_t idOrigen, uint32_t idDestino) const {
    if (idOrigen >= _nodos.size() || idDestino >= _nodos.size()) {
        return DynamicArray<const Node*>();
    }

    if (idOrigen == idDestino) {
        DynamicArray<const Node*> path;
        path.push_back(&_nodos[idOrigen]);
        return path;
    }

    DynamicArray<int> parent(_nodos.size());
    for (uint32_t i = 0; i < _nodos.size(); ++i) {
        parent.push_back(-1);
    }
    
    DynamicArray<bool> visited(_nodos.size());
    for (uint32_t i = 0; i < _nodos.size(); ++i) {
        visited.push_back(false);
    }
    
    DynamicArray<uint32_t> queue;
    queue.push_back(idOrigen);
    visited[idOrigen] = true;
    
    bool found = false;
    uint32_t queueIndex = 0;
    
    while (queueIndex < queue.size() && !found) {
        uint32_t currentId = queue[queueIndex++];
        const Node& currentNode = _nodos[currentId];

        for (uint32_t k = 0; k < currentNode._output.size(); ++k) {
            const Node* neighbor = currentNode._output[k];
            if (!neighbor) continue;
    
            uint32_t neighborId = neighbor->_id;
            if (!visited[neighborId]) {
                visited[neighborId] = true;
                parent[neighborId] = static_cast<int>(currentId);

                if (neighborId == idDestino) {
                    found = true;
                    break;
                }

                queue.push_back(neighborId);
            }
        }
    }

    if (!found) {
        return DynamicArray<const Node*>();
    }

    DynamicArray<const Node*> path;
    int current = static_cast<int>(idDestino);

    while (current != -1) {
        path.push_back(&_nodos[current]);
        current = parent[current];
    }

    for (uint32_t i = 0; i < path.size() / 2; ++i) {
        const Node* temp = path[i];
        path[i] = path[path.size() - 1 - i];
        path[path.size() - 1 - i] = temp;
    }
    
    return path;
}

void Arcane::applyPathHighlight(const DynamicArray<const Node*>& path,
                                glm::vec3 highlightColor) {
    assignArrowColors();
    _dirty = true;

    if (path.size() < 2) return;

    for (uint32_t i = 0; i + 1 < path.size(); ++i) {
        const Node* from = path[i];
        const Node* to = path[i + 1];

        if (!from || !to) continue;

        for (Arrow& arrow : _flechas) {
            if (arrow._origen && arrow._destino &&
                arrow._origen->_id == from->_id &&
                arrow._destino->_id == to->_id) {

                arrow._color = highlightColor;
                break;
            }
        }
    }
}
    