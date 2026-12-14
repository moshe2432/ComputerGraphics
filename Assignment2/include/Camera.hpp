#pragma once
#include "Ray.hpp"

// The camera turns a 2D image location into a 3D viewing ray. It does not
// decide what the ray hits or what color the pixel should be.
class Camera
{
public:
   // Defaults allow Camera() to construct a usable Phase 1 camera.
   // Each vec4 matches a file record: xyz is a vector, w is a screen dimension.
   Camera(glm::vec4 eye = {0, 0, 4, 4}, glm::vec4 up = {0, 1, 0, 2},
          glm::vec4 forward = {0, 0, -1, 2});
   // column/row are zero-based; width/height are image dimensions in pixels.
   // The trailing const means generating a ray does not modify this camera.
   Ray rayForPixel(int column, int row, int width, int height) const;

   glm::vec3 position; // Eye location in world coordinates, not on the screen.
   // Preserve Phase 2 parameters, although rayForPixel implements Phase 1 only.
   glm::vec3 up;         // Intended vertical screen direction (u.xyz).
   glm::vec3 forward;    // Direction from the eye toward the screen (f.xyz).
   float screenDistance; // Eye-to-screen distance in world units (e.w).
   float screenHeight;   // World-space height (u.w), not pixel resolution.
   float screenWidth;    // World-space width (f.w), not pixel resolution.
};
