#pragma once
#include "Object.hpp"

// Public inheritance means a Sphere can be used wherever an Object is expected.
// PhysicalObject is an alias for Object, not an extra layer of geometry.
class Sphere : public Object
{
public:
    // Input packs center.xyz and radius.w; unpack them into meaningful fields.
    // explicit prevents a vec4 from being silently converted into a Sphere.
    explicit Sphere(glm::vec4 data, SurfaceType type = SurfaceType::Normal);
    const char *shapeName() const override { return "sphere"; }
    glm::vec3 center; // World-space center; not a point on the sphere surface.
    float radius;     // Positive distance from the center to every surface point.
    std::optional<float> intersect(const Ray &ray) const override;
};
