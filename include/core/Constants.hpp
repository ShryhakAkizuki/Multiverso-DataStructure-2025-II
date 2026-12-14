#pragma once
#include <cstdint>

// Constantes centralizadas de la aplicacion.
namespace app {
inline constexpr float    kSphereRadius    = 0.2f;
inline constexpr float    kArrowThickness  = 1.0f;
inline constexpr float    kFovDegrees      = 45.0f;
inline constexpr float    kNearPlane       = 0.1f;
inline constexpr float    kFarPlane        = 100.0f;
inline constexpr uint8_t  kMaxConnections  = 6;
}