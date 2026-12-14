#pragma once
#include "Material.hpp"
#include "Ray.hpp"
#include <optional>

// Shared data for visible geometry. Lights are not geometric objects here.
class Object
{
public:
    // The initializer list constructs surfaceType directly from the argument.
    explicit Object(SurfaceType type = SurfaceType::Normal) : surfaceType(type) {}
    // Scene owns derived objects through base pointers; destruction must be virtual.
    virtual ~Object() = default;
    // A pure virtual method makes Object abstract. Derived classes supply the
    // name, and calls through Object pointers select that derived implementation.
    virtual const char *shapeName() const = 0;

    Material material;
    SurfaceType surfaceType;
    // Learning milestone: add virtual intersection/normal methods when implementing
    // ray casting. No dummy intersection is supplied: loading is not rendering.

    virtual std::optional<float> intersect(const Ray &ray) const = 0;
};
