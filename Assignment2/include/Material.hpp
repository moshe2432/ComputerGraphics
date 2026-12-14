#pragma once
#include <glm/glm.hpp>

// The tag selects the eventual shading algorithm, independently of geometry.
// enum class keeps the names scoped: write SurfaceType::Reflective.
enum class SurfaceType { Normal, Reflective, Transparent };

struct Material
{
    // Reflectance coefficients multiply incoming light per RGB channel.
    // Both ambient and diffuse start from the file c record.
    glm::vec3 ambient{0.0f};
    glm::vec3 diffuse{0.0f};
    glm::vec3 specular{0.7f}; // Default for the later Phong implementation (page 6).
    // Phong exponent: higher values produce narrower specular highlights.
    // It controls highlight shape, rather than multiplying overall brightness.
    float shininess{1.0f};
};
