#include "Plane.hpp"

#include <cmath>
#include <stdexcept>

Plane::Plane(glm::vec4 coefficients, SurfaceType type) : Object(type)
{
    const glm::vec3 rawNormal(coefficients); // slices the last component, leaving (a,b,c) for the normal.
    // The raw normal may have any nonzero length in the input file.
    const float lengthSquared = glm::dot(rawNormal, rawNormal);
    if (lengthSquared == 0.0f)
        throw std::invalid_argument("plane normal cannot be zero");
    // Q0 = -d*n / dot(n,n) satisfies n dot Q0 + d = 0.
    // Find this point BEFORE normalizing, so d keeps its original meaning.
    point = -coefficients.w * rawNormal / lengthSquared; // w is the last component of the vec4, which is d.
    normal = glm::normalize(rawNormal);
}

std::optional<float> Plane::intersect(const Ray &ray) const
{
    // A direction perpendicular to the normal runs parallel to the plane.
    constexpr float parallelTolerance = 1e-6f;
    const float denominator = glm::dot(normal, ray.direction);
    if (std::abs(denominator) < parallelTolerance)
        return std::nullopt;

    // Solve normal · (ray.origin + t * ray.direction - point) = 0.
    const float t = glm::dot(normal, point - ray.origin) / denominator;
    if (t <= 0.0f)
        return std::nullopt;

    return t;
}

glm::vec3 checkerboardColor(glm::vec3 rgbColor, glm::vec3 hitPoint)
{
    // This supplied pattern uses world x/y coordinates; it is not a general
    // plane-local UV mapping. Later apply it only to the diffuse coefficient.
    const float scaleParameter = 0.5f;
    float checkerboard = 0.0f;

    // Divide by the square size and floor to choose a grid cell. The negative
    // branches preserve the assignment's supplied convention across the axes.
    if (hitPoint.x < 0.0f)
    {
        checkerboard += std::floor((0.5f - hitPoint.x) / scaleParameter);
    }
    else
    {
        checkerboard += std::floor(hitPoint.x / scaleParameter);
    }

    if (hitPoint.y < 0.0f)
    {
        checkerboard += std::floor((0.5f - hitPoint.y) / scaleParameter);
    }
    else
    {
        checkerboard += std::floor(hitPoint.y / scaleParameter);
    }

    // For the nonnegative integer sum above: even/2 has fractional part 0,
    // odd/2 has fractional part 0.5. Doubling yields alternating 0 and 1.
    checkerboard = (checkerboard * 0.5f) -
                   static_cast<int>(checkerboard * 0.5f);
    checkerboard *= 2.0f;

    if (checkerboard > 0.5f)
    {
        return 0.5f * rgbColor;
    }

    return rgbColor;
}
