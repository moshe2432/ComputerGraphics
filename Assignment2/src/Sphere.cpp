#include "Sphere.hpp"
#include <stdexcept>
#include <cmath>

// Initialize the base object with its shading type, then unpack geometry.
// center(data) copies xyz from vec4; radius(data.w) reads its fourth component.
// Members are initialized before the constructor body runs.
Sphere::Sphere(glm::vec4 data, SurfaceType type)
    : Object(type), center(data), radius(data.w)
{
    // Reject degenerate spheres. Throwing aborts construction, so callers never
    // receive a successfully constructed Sphere with an invalid radius.
    if (!(radius > 0.0f))
        throw std::invalid_argument("sphere radius must be positive");
}

std::optional<float> Sphere::intersect(const Ray &ray) const
{
    // Compute the vector from the ray origin to the sphere center.
    const glm::vec3 oc = ray.origin - center; // oc = M = Origin - Center

    // Quadratic coefficients for the intersection equation.
    const float a = glm::dot(ray.direction, ray.direction);
    const float b = 2.0f * glm::dot(oc, ray.direction);
    const float c = glm::dot(oc, oc) - radius * radius;

    // Compute the discriminant to determine if there are real roots.
    const float discriminant = b * b - 4 * a * c;
    if (discriminant < 0)
    {
        // No real roots; the ray does not intersect the sphere.
        return std::nullopt;
    }
    else
    {
        // Compute the two roots of the quadratic equation.
        const float sqrtDiscriminant = std::sqrt(discriminant);
        const float t1 = (-b - sqrtDiscriminant) / (2.0f * a);
        const float t2 = (-b + sqrtDiscriminant) / (2.0f * a);

        // Return the smallest positive root, if any.
        if (t1 > 0.0f)
            return t1;
        else if (t2 > 0.0f)
            return t2;
        else
            return std::nullopt; // Both roots are negative; intersection is behind the ray origin.
    }
}
