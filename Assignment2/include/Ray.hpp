#pragma once
#include <glm/glm.hpp>

struct Ray
{
    glm::vec3 origin;
    glm::vec3 direction; // Camera produces unit directions.
    // Parametric line: P(t) = origin + t * direction; forward hits have t > 0.
    glm::vec3 at(float t) const { return origin + t * direction; }
};
