#pragma once
#include "Object.hpp"

glm::vec3 checkerboardColor(glm::vec3 rgbColor, glm::vec3 hitPoint);

class Plane : public Object
{
public:
    // Input is (a,b,c,d), describing ax + by + cz + d = 0.
    explicit Plane(glm::vec4 coefficients, SurfaceType type = SurfaceType::Normal);
    const char *shapeName() const override { return "plane"; }
    glm::vec3 normal; // Unit normal, useful for later lighting and intersections.
    glm::vec3 point;  // Any point Q0 on the plane.
    std::optional<float> intersect(const Ray &ray) const override;
};
