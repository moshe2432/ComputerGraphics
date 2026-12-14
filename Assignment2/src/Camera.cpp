#include "Camera.hpp"
#include <stdexcept>

// The colon starts a member initializer list. Constructing a vec3 from vec4
// keeps xyz; we save w separately so its meaning is explicit.
Camera::Camera(glm::vec4 eye, glm::vec4 upData, glm::vec4 forwardData)
    : position(eye), screenDistance(eye.w), up(upData), screenHeight(upData.w),
      forward(forwardData), screenWidth(forwardData.w) {}

Ray Camera::rayForPixel(int column, int row, int width, int height) const
{
    if (width <= 0 || height <= 0 || column < 0 || column >= width || row < 0 || row >= height)
        throw std::invalid_argument("invalid image dimensions or pixel coordinates");
    // Phase 1: fixed screen [-1,1] x [-1,1] at z=0. Sample pixel CENTERS.
    // Image rows increase downward, whereas world y increases upward.
    // Divide by the resolution to get a fraction across the screen, multiply
    // by its world-space size (2), then offset to the left/top edge.
    const float x = -1.0f + 2.0f * (column + 0.5f) / width;
    const float y =  1.0f - 2.0f * (row + 0.5f) / height;
    // Destination minus origin points FROM the eye TO the sampled screen point.
    const glm::vec3 direction = glm::vec3(x, y, 0.0f) - position;
    // dot(v,v) is squared length. A zero vector cannot be normalized.
    if (glm::dot(direction, direction) == 0.0f)
        throw std::invalid_argument("camera coincides with the sampled screen point");
    // Normalizing preserves direction while making length 1, so ray t can
    // represent world-space distance. Braces initialize Ray's two fields.
    return {position, glm::normalize(direction)};
}
