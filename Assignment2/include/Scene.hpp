#pragma once
#include <memory>
#include <string>
#include <vector>
#include "AmbientLight.hpp"
#include "Camera.hpp"
#include "Light.hpp"
#include "Object.hpp"

class Scene
{
public:
    // Factory: construct a complete scene or throw with an input error.
    // static means no existing Scene is needed: Scene::load("scene.txt").
    // const string& reads the path without copying or modifying the string.
    static Scene load(const std::string &path);

    Camera camera;
    AmbientLight ambient;
    glm::vec3 background{0.0f}; // Scalar vec3 construction sets all channels to 0.
    // unique_ptr gives the scene sole ownership and preserves derived types.
    // vector<Object> would slice off sphere/plane data (and Object is abstract).
    // A vector grows as records are read. Destroying it automatically destroys
    // its unique_ptr elements and the objects they own. Scene is movable,
    // but cannot be copied because unique ownership cannot be duplicated.
    std::vector<std::unique_ptr<Object>> objects;
    std::vector<std::unique_ptr<Light>> lights;

    std::optional<float> getIntersection(const Ray &ray, Object *&closestObject) const;
    glm::vec3 getPixelColor(const Ray &ray, Object *closestObject, float closestT) const;
    glm::vec3 normalAt(const glm::vec3 &point, const Object *object) const;
    glm::vec3 traceRay(const Ray &ray, int bouncesLeft = 3) const;
};
