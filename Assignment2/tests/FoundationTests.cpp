#include "Scene.hpp"
#include "Plane.hpp"
#include "Sphere.hpp"
#include "SpotLight.hpp"
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
bool close(float a, float b) { return std::abs(a - b) < 0.00001f; }

int main(int argc, char** argv) {
    try {
        check(argc == 3, "expected scene directory and scratch directory");
        int count = 0;
        for (const auto& entry : std::filesystem::directory_iterator(argv[1])) {
            if (entry.path().extension() == ".txt") {
                Scene::load(entry.path().string());
                ++count;
            }
        }
        check(count == 9, "expected all nine supplied scenes");
        const Scene scene = Scene::load((std::filesystem::path(argv[1]) / "scene1.txt").string());
        check(scene.objects.size() == 3 && scene.lights.size() == 2, "scene1 counts");
        const auto* plane = dynamic_cast<const Plane*>(scene.objects[0].get());
        const auto* sphere = dynamic_cast<const Sphere*>(scene.objects[1].get());
        check(plane && sphere, "derived geometry retained");
        check(close(glm::dot(glm::vec3(0, -0.5f, -1), plane->point) - 3.5f, 0), "plane point satisfies original equation");
        check(close(glm::length(plane->normal), 1), "unit plane normal");
        check(close(sphere->radius, 0.5f) && close(sphere->material.diffuse.r, 1), "sphere and color mapping");
        const auto* spot = dynamic_cast<const SpotLight*>(scene.lights[0].get());
        check(spot && close(spot->position.x, 2) && close(spot->cutoffCosine, 0.6f), "spot position mapping");
        check(close(scene.lights[1]->intensity.r, 0.7f), "light intensity mapping");
        const Ray center = scene.camera.rayForPixel(0, 0, 1, 1);
        check(close(center.direction.z, -1), "center ray");
        const Ray corner = scene.camera.rayForPixel(0, 0, 2, 2);
        const glm::vec3 screenPoint = corner.at(-corner.origin.z / corner.direction.z);
        check(close(screenPoint.x, -0.5f) && close(screenPoint.y, 0.5f), "pixel centers and row orientation");

        const auto scratch = std::filesystem::path(argv[2]) / "foundation-test-scene.txt";
        auto loadText = [&](const std::string& text) {
            { std::ofstream file(scratch); file << text; }
            return Scene::load(scratch.string());
        };
        // A directional light before a spotlight must not consume a p record.
        const Scene mixed = loadText("e 0 0 4 4\na 0 0 0 1\nd 0 0 -1 0\nd 0 -1 0 1\np 3 2 1 0.5\ni 1 0 0 1\ni 0 1 0 1\n");
        const auto* secondSpot = dynamic_cast<const SpotLight*>(mixed.lights[1].get());
        check(secondSpot && close(secondSpot->position.x, 3), "spot-only indexing");
        for (const std::string& bad : {
            "e 0 0 4 4\na 0 0 0 1\no 0 0 -2 1\n", // missing color
            "e 0 0 4 4\na 0 0 0 1\nd 0 0 -1 1\ni 1 1 1 1\n", // missing position
            "e 0 0 4 4\na 0 0 0 1\no 0 0 0 -1\nc 1 0 0 10\n", // zero normal
            "e 0 0 4 4\na 0 0 0 1\nt 0 1 0 -1\nc 1 0 0 10\n", // transparent plane
            "e 0 0 4 4\na 0 0 0 1\nx 1 2 3 4\n", // unknown tag
            "e 0 0\n"}) {
            bool rejected = false;
            try { loadText(bad); } catch (const std::runtime_error&) { rejected = true; }
            check(rejected, "malformed scene must be rejected");
        }
        std::filesystem::remove(scratch);
        std::cout << "All foundation checks passed; loaded " << count << " supplied scenes.\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
