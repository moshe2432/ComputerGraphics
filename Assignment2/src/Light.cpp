#include "Light.hpp"
#include "SpotLight.hpp"
#include <stdexcept>

Light::Light(glm::vec3 rgb, glm::vec3 travelDirection) : intensity(rgb)
{
    // dot(v,v) = x*x + y*y + z*z. Reject zero before dividing by its length.
    if (glm::dot(travelDirection, travelDirection) == 0.0f)
        throw std::invalid_argument("light direction cannot be zero");
    // Unit vectors let later dot products measure cosines of angles.
    direction = glm::normalize(travelDirection);
}

// Initialize the inherited Light portion first, then the spotlight fields.
// position(data) drops w; cutoffCosine(data.w) preserves it separately.
SpotLight::SpotLight(glm::vec3 rgb, glm::vec3 dir, glm::vec4 data)
    : Light(rgb, dir), position(data), cutoffCosine(data.w)
{
    // Any real angle has a cosine in [-1,1]; no trigonometric conversion here.
    if (cutoffCosine < -1.0f || cutoffCosine > 1.0f)
        throw std::invalid_argument("spotlight cutoff cosine must be in [-1,1]");
}
