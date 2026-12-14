# Assignment 2: scene-loading foundation

This checkpoint sets up the data described through PDF page 5. It loads scenes
and generates Phase 1 camera rays. It does **not** render an image yet.
Intersections, Phong shading, shadows, reflection, refraction, the free camera,
and PNG output remain exercises. `RayTracer` is explicitly a placeholder.

## Build and run

From the repository root, with CMake, a C++17 compiler, and GLM installed:

```sh
cmake -S Assignment2 -B Assignment2/build
cmake --build Assignment2/build
./Assignment2/build/assignment2 Assignment2/scenes/scene1.txt
ctest --test-dir Assignment2/build --output-on-failure
```

If CMake cannot find GLM, set `-Dglm_DIR=/path/to/the/directory/containing/glmConfig.cmake`.
The executable takes a scene path relative to your current working directory.
For scene1 it reports three objects, two lights, and center-ray direction (0,0,-1).
It does not overwrite the supplied reference PNGs.

## Read the code in this order

1. `include/Ray.hpp`: a ray is an origin and direction. `at(t)` evaluates
   **P(t) = origin + t * direction**. With a unit direction, t is a distance.
2. `include/Material.hpp`, `Object.hpp`, `Sphere.hpp`, `Plane.hpp`: geometry
   and surface behavior are separate. A sphere can be normal, reflective, or
   transparent without needing three sphere subclasses.
3. `include/Light.hpp`, `DirectionalLight.hpp`, `SpotLight.hpp`, `AmbientLight.hpp`:
   directional and spot lights share intensity and travel direction; only a spot
   has a position and cutoff. Ambient light is a separate scene-wide value.
4. `include/Scene.hpp`: the scene owns the camera, objects, and lights.
5. `src/Scene.cpp`: collect input records first, then pair their ordered lists.
6. `src/Camera.cpp`: convert an image pixel to a point on the fixed screen.
7. `src/main.cpp`: load, inspect, and handle errors at the application boundary.

## How page 5 maps into C++

| Tag | First three numbers | Fourth number | Destination |
| --- | --- | --- | --- |
| `e` | Eye position | Screen distance | Camera |
| `u` | Up vector | Screen height | Camera, stored for Phase 2 |
| `f` | Forward vector | Screen width | Camera, stored for Phase 2 |
| `a` | Ambient RGB | Ignored | Scene ambient intensity |
| `d` | Light travel direction | 0 directional, 1 spot | Light subclass |
| `p` | Spot position | Cutoff cosine | Next spotlight only |
| `i` | Light RGB intensity | Ignored | Next light of either kind |
| `o/r/t` | Center or plane normal | Radius if positive; plane d otherwise | Geometry and surface type |
| `c` | Ambient and diffuse RGB | Shininess | Next object's material |

The fourth value is metadata, not a homogeneous coordinate throughout this
format. `glm::vec4` is convenient at the parser boundary; named fields make the
stored scene easier to understand.

Colors match **all objects in order**, including reflective and transparent
objects. Intensities match **all lights in order**. Positions match **only
spotlights in order**. This is why the parser uses a separate `spotIndex`.
Do not assume that a color follows its object immediately: the supplied files
group the records together. Keep a `c` record even for `r/t`; their eventual
shading ignores its color but its position in the list still matters.

For example, `o -0.7 -0.7 -2.0 0.5` creates a sphere centered at (-0.7,-0.7,-2)
with radius 0.5. `o 0 -0.5 -1 -3.5` creates the plane
`-0.5*y - z - 3.5 = 0`.

## Why these C++ choices?

A header declares a class's interface; its `.cpp` defines nontrivial behavior.
`#pragma once` prevents duplicate inclusion. A method marked `const` promises
not to change its object. `override` asks the compiler to check that a method
really overrides a virtual base method.

`Scene::load` is `static`: call it without already having a scene. It returns a
fully constructed scene or throws an exception. `main` catches the error and
returns a nonzero exit code.

`std::unique_ptr<Object>` owns one heap-allocated derived object. Storing
`Sphere` values in `vector<Object>` would discard their sphere-specific fields
(object slicing). `make_unique<Sphere>` creates an owned sphere; `std::move`
transfers ownership into the vector. The virtual base destructor ensures the
actual derived object is destroyed correctly. You do not need manual `delete`.
`PhysicalObject` is an alias for `Object`, retaining your existing name without
introducing a redundant second base class. `shapeName()` is currently the small
polymorphic interface; intersection methods can be added at the next milestone.

## The geometry behind the setup

For plane coefficients `(n,d)`, choose `Q0 = -d*n / dot(n,n)`. Substitution gives
`dot(n,Q0) + d = 0`, so Q0 lies on the plane. Only then normalize n. Normalizing
n while keeping the original d would generally move the plane.

The Phase 1 screen spans x and y from -1 to +1 at z=0. For image width W and
height H, pixel (column,row) has center:

```text
x = -1 + 2 * (column + 0.5) / W
y =  1 - 2 * (row    + 0.5) / H
ray.direction = normalize((x,y,0) - eye)
```

The `+0.5` samples centers instead of edges; the minus in y converts downward
image rows into upward world coordinates. PDF page 2 calls (-1,-1,0) an upper
corner, but the coordinates describe the lower-left corner; the code follows
the coordinates. Phase 1 always uses this fixed square even for a nonsquare
image. The stored screen dimensions and up/forward vectors are for Phase 2.

A light's input direction describes light travel. For a later directional-light
Phong calculation, the vector **toward the light** is its negative. A spot's
cutoff is already a cosine: compare it to a dot product of unit vectors without
calling cosine again.

The existing checkerboard helper is preserved. Later apply it to the plane's
**diffuse** color only, leaving ambient and specular unchanged.

## Validation and explicit choices

The loader checks record sizes, finite numbers, unknown/duplicate tags, matching
record counts, nonzero plane normals/light directions, light type flags, cutoff
range, and nonnegative shininess. Errors identify the file and line; errors
about missing records are reported at the end of the file. Blank lines and `#`
comments are accepted. `e` and `a` are required; `u/f` are optional for Phase 1.
Phase 2 validation of its camera basis and dimensions belongs with that feature.

Page 4 limits transparency to spheres, although page 5 uses broader language:
this loader rejects transparent planes. Material specular defaults to (0.7,0.7,0.7)
in preparation for the page 6 mapping; it is not used by this checkpoint.

The foundation test loads all nine supplied scenes, checks geometry/material/light
mapping, tests plane normalization and pixel centers, exercises mixed light
ordering, and rejects several malformed scenes. It does not validate rendering.

## Suggested next exercises

1. Add a hit record containing t, position, normal, and the object pointer.
   Define a virtual intersection method on Object, then implement the sphere
   quadratic. Select the nearest positive root; a ray inside a sphere needs its
   exit root.
2. Implement plane intersection and select the closest hit across all objects.
   Try a one-sphere scene and color hits with the material's diffuse color.
3. Write pixels using the existing stb header. Put `STB_IMAGE_WRITE_IMPLEMENTATION`
   in exactly one translation unit.
4. Add ambient, diffuse, and specular lighting, then the free camera, shadows,
   and recursive mirror/glass rays. Use the assignment's full formula and
   recursion rules when you reach those stages.

Before moving on, explain why there are two different light indices, why plane
normalization must preserve the plane, and why the top-left pixel has positive y.
