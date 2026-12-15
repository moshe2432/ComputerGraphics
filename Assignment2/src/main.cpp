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

        const Sphere sphere(glm::vec4(0.0f, 0.0f, -2.0f, 0.5f), SurfaceType::Normal);
        // -z - 3 = 0 puts the checkerboard behind the whole sphere.
        const Plane plane(glm::vec4(0.5f, 1.0f, -1.0f, -3.0f), SurfaceType::Normal);
        const Scene scene = Scene::load(argv[1]);
        std::cout << "Loaded " << scene.objects.size() << " objects and "
                  << scene.lights.size() << " lights\n";
        for (const auto &object : scene.objects)
            std::cout << "  " << object->shapeName() << '\n';
        for (const auto &light : scene.lights)
            std::cout << "  " << light->typeName() << '\n';
        std::vector<unsigned char> pixels(imageWidth * imageHeight * 3);

        for (int row = 0; row < imageHeight; ++row)
        {
            for (int column = 0; column < imageWidth; ++column)
            {
                const Ray ray = scene.camera.rayForPixel(column, row, imageWidth, imageHeight);
                Object *closestObject = nullptr;
                std::optional<float> closestT = scene.getIntersection(ray, closestObject);
                glm::vec3 pixelColor = glm::vec3(0.0f); // Default to black
                if (closestT.has_value() && closestObject->surfaceType != SurfaceType::Normal)
                {
                    pixelColor = scene.traceRay(ray);
                }
                else if (closestT.has_value() && closestObject != nullptr)
                {
                    pixelColor = scene.getPixelColor(ray, closestObject, closestT.value());
                }
                const glm::vec3 rgb = glm::clamp(pixelColor, glm::vec3(0.0f), glm::vec3(1.0f)) * 255.0f;

                const int index = (row * imageWidth + column) * 3;
                pixels[index] = static_cast<unsigned char>(rgb.r);
                pixels[index + 1] = static_cast<unsigned char>(rgb.g);
                pixels[index + 2] = static_cast<unsigned char>(rgb.b);
            }
        }
        const int rowStride = imageWidth * 3; // Three RGB bytes per pixel.
        if (!stbi_write_png("test_with_transparency.png", imageWidth, imageHeight, 3, pixels.data(), rowStride))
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
