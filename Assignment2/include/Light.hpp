#pragma once
#include <glm/glm.hpp>

// Common interface for direct lights. AmbientLight is separate because its
// contribution does not depend on a direction or visibility to a source.
class Light
{
public:
    Light(glm::vec3 rgb, glm::vec3 travelDirection);
    // Deleting a derived light through a Light pointer must run its destructor.
    // = default asks the compiler to generate the destructor body.
    virtual ~Light() = default;
    // = 0 makes this pure virtual: Light is abstract, so create a concrete
    // DirectionalLight or SpotLight instead. const char* refers to a name literal.
    virtual const char* typeName() const = 0;
    glm::vec3 intensity; // Per-channel RGB strength, used in later shading.
    // Direction the light travels. Later Phong uses the OPPOSITE direction
    // for the vector from a surface toward a directional light.
    glm::vec3 direction;
};
