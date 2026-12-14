#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "Scene.hpp"
#include <exception>
#include <iostream>
#include <Sphere.hpp>
#include <vector>
#include "Plane.hpp"

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "Usage: " << argv[0] << " <scene.txt>\n";
        return 1;
    }
    try
    {
        constexpr int imageHeight = 800;
        constexpr int imageWidth = 800;

        const Camera camera;
        const Sphere sphere(glm::vec4(0.0f, 0.0f, -2.0f, 0.5f), SurfaceType::Normal);
        // -z - 3 = 0 puts the checkerboard behind the whole sphere.
        const Plane plane(glm::vec4(0.0f, 0.0f, -1.0f, -3.0f), SurfaceType::Normal);
        // const Scene scene = Scene::load(argv[1]);
        // std::cout << "Loaded " << scene.objects.size() << " objects and "
        //           << scene.lights.size() << " lights\n";
        // for (const auto &object : scene.objects)
        //     std::cout << "  " << object->shapeName() << '\n';
        // for (const auto &light : scene.lights)
        //     std::cout << "  " << light->typeName() << '\n';
        std::vector<unsigned char> pixels(imageWidth * imageHeight);
        for (int row = 0; row < imageHeight; ++row)
        {
            for (int column = 0; column < imageWidth; ++column)
            {
                const Ray ray = camera.rayForPixel(column, row, imageWidth, imageHeight);
                // std::cout << "Ray for pixel (" << column << ", " << row << "): "
                //           << "Origin(" << ray.origin.x << ", " << ray.origin.y << ", " << ray.origin.z << "), "
                //           << "Direction(" << ray.direction.x << ", " << ray.direction.y << ", " << ray.direction.z << ")\n";
                const auto sphereHit = sphere.intersect(ray);
                const auto planeHit = plane.intersect(ray);
                const int pixelIndex = row * imageWidth + column;

                // The smaller hit distance is the surface the camera sees first.
                if (sphereHit.has_value() &&
                    (!planeHit.has_value() || sphereHit.value() < planeHit.value()))
                {
                    // Darker than either checker square so the outline is visible.
                    pixels[pixelIndex] = 32;
                }
                else if (planeHit.has_value())
                {
                    const glm::vec3 hitPoint = ray.at(planeHit.value());
                    const glm::vec3 color = checkerboardColor(glm::vec3(1.0f), hitPoint);
                    pixels[pixelIndex] = static_cast<unsigned char>(color.r * 255.0f);
                }
            }
            // std::cout << '\n';
        }
        if (!stbi_write_png("test_sphere_and_plane.png", imageWidth, imageHeight, 1, pixels.data(), imageWidth))
        {
            std::cerr << "Failed to write PNG file\n";
            return 1;
        }
    }
    catch (const std::exception &error)
    {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
