#pragma once
#include <glm/glm.hpp>

// Ambient light has no position or direction and needs no shadow ray.
struct AmbientLight
{
    // struct members are public by default. The default argument makes the
    // initial ambient intensity black; the a record replaces it during loading.
    explicit AmbientLight(glm::vec3 rgb = glm::vec3(0.0f)) : intensity(rgb) {}
    glm::vec3 intensity;
};
