#include "Plane.hpp"

#include <cmath>

glm::vec3 checkerboardColor(glm::vec3 rgbColor, glm::vec3 hitPoint)
{
    const float scaleParameter = 0.5f;
    float checkerboard = 0.0f;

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

    checkerboard = (checkerboard * 0.5f) -
        static_cast<int>(checkerboard * 0.5f);
    checkerboard *= 2.0f;

    if (checkerboard > 0.5f)
    {
        return 0.5f * rgbColor;
    }

    return rgbColor;
}
