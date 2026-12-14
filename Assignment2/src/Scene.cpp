#include "Scene.hpp"
#include "DirectionalLight.hpp"
#include "SpotLight.hpp"
#include "Sphere.hpp"
#include "Plane.hpp"
#include <cmath>
#include <fstream>
#include <sstream>
#include <stdexcept>

Scene Scene::load(const std::string &path)
{
    // ifstream owns the open file and closes it automatically when this
    // function exits, including when an exception interrupts loading.
    std::ifstream input(path);
    if (!input)
        throw std::runtime_error("cannot open scene: " + path);

    // Two passes: first collect records, then connect them by their order.
    // A 'c' need not immediately follow its object, nor 'i' its light.
    glm::vec4 eye(0, 0, 4, 4), up(0, 1, 0, 2), forward(0, 0, -1, 2), ambient(0);
    bool hasEye = false, hasUp = false, hasForward = false, hasAmbient = false;
    struct ObjectRecord
    {
        char tag;
        glm::vec4 data;
    };
    std::vector<ObjectRecord> objectRecords;
    std::vector<glm::vec4> colors, directions, positions, intensities;
    std::string line;
    std::size_t lineNumber = 0;
    // A lambda is a small local function. [&] captures local variables by
    // reference, so each call sees the current lineNumber and original path.
    auto fail = [&](const std::string &message)
    {
        throw std::runtime_error(path + ":" + std::to_string(lineNumber) + ": " + message);
    };
    while (std::getline(input, line))
    {
        ++lineNumber;
        // Blank lines and # comments are convenient extensions to the format.
        line = line.substr(0, line.find('#'));
        // Parse one line independently so missing numbers cannot accidentally
        // be taken from the next record. >> skips whitespace automatically.
        std::istringstream record(line);
        char tag;
        if (!(record >> tag))
            continue;
        glm::vec4 value;
        if (!(record >> value.x >> value.y >> value.z >> value.w))
            fail("expected a tag followed by four numbers");
        std::string extra;
        if (record >> extra)
            fail("unexpected text after four numbers");
        for (int component = 0; component < 4; ++component)
            if (!std::isfinite(value[component]))
                fail("values must be finite");
        // Reference parameters update the original destination and seen flag.
        // This shares the duplicate-record check across e, u, f, and a.
        auto single = [&value, &fail](glm::vec4 &destination, bool &seen)
        {
            if (seen)
                fail("duplicate camera/ambient record");
            destination = value;
            seen = true;
        };
        switch (tag)
        {
        case 'e':
            single(eye, hasEye);
            break;
        case 'u':
            single(up, hasUp);
            break;
        case 'f':
            single(forward, hasForward);
            break;
        case 'a':
            single(ambient, hasAmbient);
            break;
        case 'o':
        case 'r':
        case 't':
            if (value.w <= 0 && glm::dot(glm::vec3(value), glm::vec3(value)) == 0)
                fail("plane normal cannot be zero");
            // Page 4 limits transparency to spheres, despite the broader page 5 wording.
            if (tag == 't' && value.w <= 0)
                fail("transparency supports spheres only");
            objectRecords.push_back({tag, value});
            break;
        case 'c':
            if (value.w < 0)
                fail("shininess must be nonnegative");
            colors.push_back(value);
            break;
        case 'd':
            if (value.w != 0 && value.w != 1)
                fail("light type must be 0 or 1");
            if (glm::dot(glm::vec3(value), glm::vec3(value)) == 0)
                fail("light direction cannot be zero");
            directions.push_back(value);
            break;
        case 'p':
            if (value.w < -1 || value.w > 1)
                fail("cutoff cosine must be in [-1,1]");
            positions.push_back(value);
            break;
        case 'i':
            intensities.push_back(value);
            break;
        default:
            fail(std::string("unknown tag: ") + tag);
        }
    }
    if (input.bad())
        fail("failed while reading scene");
    if (!hasEye || !hasAmbient)
        fail("scene requires e and a records");
    // u/f are optional in Phase 1; stored defaults make the state explicit.
    if (colors.size() != objectRecords.size())
        fail("expected one c per object (including r/t)");
    if (intensities.size() != directions.size())
        fail("expected one i per d");
    std::size_t spotCount = 0;
    for (const auto &direction : directions)
        if (direction.w == 1)
            ++spotCount;
    if (positions.size() != spotCount)
        fail("expected one p per spotlight");

    Scene scene;
    scene.camera = Camera(eye, up, forward);
    scene.ambient = AmbientLight(glm::vec3(ambient));
    for (std::size_t index = 0; index < objectRecords.size(); ++index)
    {
        const auto &record = objectRecords[index];
        const SurfaceType type = record.tag == 'r'   ? SurfaceType::Reflective
                                 : record.tag == 't' ? SurfaceType::Transparent
                                                     : SurfaceType::Normal;
        // The pointer type is Object, but the allocated instance retains its
        // actual Sphere/Plane type and all of that type's geometry fields.
        std::unique_ptr<Object> object;
        if (record.data.w > 0)
            object = std::make_unique<Sphere>(record.data, type);
        else
            object = std::make_unique<Plane>(record.data, type);
        // Keep c records for every object so their order remains aligned.
        // Future reflective/refractive shading will ignore these colors.
        object->material.ambient = glm::vec3(colors[index]);
        object->material.diffuse = glm::vec3(colors[index]);
        object->material.shininess = colors[index].w;
        // unique_ptr cannot be copied. move transfers ownership into the scene;
        // the local pointer becomes empty, and the scene controls the lifetime.
        scene.objects.push_back(std::move(object));
    }
    std::size_t spotIndex = 0;
    for (std::size_t index = 0; index < directions.size(); ++index)
    {
        if (directions[index].w == 0)
            scene.lights.push_back(std::make_unique<DirectionalLight>(
                glm::vec3(intensities[index]), glm::vec3(directions[index])));
        else
            scene.lights.push_back(std::make_unique<SpotLight>(
                glm::vec3(intensities[index]), glm::vec3(directions[index]), positions[spotIndex++]));
    }
    return scene; // Ownership moves to the caller; no manual delete is needed.
}
