#pragma once
#include "Light.hpp"

// Models a source at infinity: all incoming rays are parallel, so there is
// no source position and no distance-to-light calculation.
class DirectionalLight : public Light
{
public:
    // Inherit the base constructor: DirectionalLight(rgb, travelDirection).
    // This class needs no additional fields to initialize.
    using Light::Light;
    // override makes the compiler verify that Light declares this virtual method.
    const char* typeName() const override { return "directional"; }
};
