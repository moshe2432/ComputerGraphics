#pragma once
#include "Light.hpp"

// A finite source emitting inside a cone around its travel direction.
// Unlike a directional light, the vector toward it depends on the hit point.
class SpotLight : public Light
{
public:
    // rgb comes from i, direction from d.xyz, position/cutoff from p.
    SpotLight(glm::vec3 rgb, glm::vec3 direction, glm::vec4 positionAndCutoff);
    const char* typeName() const override { return "spotlight"; }
    glm::vec3 position;
    // Later, a point P is inside the cone when
    // dot(normalize(P - position), direction) >= cutoffCosine.
    // P == position needs separate handling because its direction is undefined.
    float cutoffCosine; // Already cos(angle), NOT an angle in degrees/radians.
};
