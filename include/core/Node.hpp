#pragma once
#include "DynamicArray.hpp"

#include <cstdint>
#include <limits>

#include <glm/glm.hpp>                  // Para glm::vec3, glm::mat4

class Node {
public:
    // ----- Constantes -----
    static constexpr uint32_t NO_ID = std::numeric_limits<uint32_t>::max();

    // ----- Atributos -----
    uint32_t _id    = NO_ID;
    uint32_t _level = NO_ID;
    uint8_t  _conexiones = 0;

    glm::vec3 _posicion = glm::vec3(0.0f);
    glm::vec3 _color = glm::vec3(1.0f);
    
    DynamicArray<Node*> _output;
    DynamicArray<Node*> _input;
    
    // ----- Constructores -----
    Node() = default;
    Node(Node&& other) noexcept = default;

    Node(uint32_t id, uint32_t level, uint8_t num_outputs, uint8_t num_inputs) :
        _id(id), _level(level),
        _conexiones(num_outputs + num_inputs) {
        
        _output = DynamicArray<Node*>(num_outputs);
        _input = DynamicArray<Node*>(num_inputs);
    }

    Node(const Node& other) :
        _id(other._id), _level(other._level),
        _conexiones(other._conexiones),
        _posicion(other._posicion), _color(other._color),
        _output(other._output), _input(other._input) {}  
    
    // ----- Destructores -----
    ~Node() = default;

    // ----- Operadores -----
    Node& operator=(const Node& other) {
        if (this != &other) {
            _id = other._id;
            _level = other._level;
            _conexiones = other._conexiones;
            _posicion = other._posicion;
            _color = other._color;
            _output = other._output;
            _input = other._input;
        }
        return *this;
    }
    
    Node& operator=(Node&& other) noexcept = default;
};