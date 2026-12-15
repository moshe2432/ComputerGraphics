#version 300 es
precision highp float;
precision highp int;

struct Camera {
    vec3 pos;
    vec3 forward;
    vec3 right;
    vec3 up;
};

struct Plane {
    vec3 point;
    vec3 normal;
    vec3 color;
};

struct Sphere {
    vec3 center;
    float radius;
    vec3 color;
    int type; // 0: opaque, 1: reflective, 2: refractive
};

struct Light {
    vec3 position;
    vec3 direction;
    vec3 color;
    float shininess;
    float cutoff; // if > 0.0 then spotlight else directional light
};

struct HitInfo {
    vec3 rayOrigin;
    vec3 rayDir;
    float t;
    vec3 baseColor;
    int inside; // 1 if inside the sphere, 0 otherwise
    vec3 hitPoint;
    vec3 normal;
    int type; // 0: diffuse, 1: reflective
};

const int TYPE_DIFFUSE = 0;
const int TYPE_REFLECTIVE = 1;
const int TYPE_REFRACTIVE = 2;

const int MAX_SPHERES = 16;
const int MAX_LIGHTS = 4;
const int MAX_DEPTH = 5;

in vec2 vUV;
out vec4 FragColor;

uniform float uTime;
uniform ivec2 uResolution; // width and height of canvas


uniform Camera cam;
uniform Sphere uSpheres[MAX_SPHERES];
uniform int uNumSpheres;

uniform Light uLights[MAX_LIGHTS];
uniform int uNumLights;

uniform Plane uPlane;

vec3 checkerboardColor(vec3 rgbColor, vec3 hitPoint) {
    // Checkerboard pattern
    float scaleParameter = 2.0;
    float checkerboard = 0.0;
    if (hitPoint.x < 0.0) {
    checkerboard += floor((0.5 - hitPoint.x) / scaleParameter);
    }
    else {
    checkerboard += floor(hitPoint.x / scaleParameter);
    }
    if (hitPoint.z < 0.0) {
    checkerboard += floor((0.5 - hitPoint.z) / scaleParameter);
    }
    else {
    checkerboard += floor(hitPoint.z / scaleParameter);
    }
    checkerboard = (checkerboard * 0.5) - float(int(checkerboard * 0.5));
    checkerboard *= 2.0;
    if (checkerboard > 0.5) {
    return 0.5 * rgbColor;
    }
    return rgbColor;
}

// replace void to your hit data type
/* intersects scene. gets ray origin and direction, returns hit data*/
/*should be hit data type*/ int intersectScene(vec3 rayOrigin, vec3 rayDir) {
    return 0;

}

// replace int to your hit data type
/* calculates color based on hit data and uv coordinates */
vec3 calcColor(/*hit data type*/ int hitInfo) {

    return vec3(0);
}

/* scales UV coordinates based on resolution
 * uv given uv are [0, 1] range
 * returns new coordinates where y range [-1, 1] and x scales according to window resolution
 */
vec2 scaleUV(vec2 uv) {
    vec2 offset = uv * 2.0 - 1.0;
    float aspectRatio = float(uResolution.x) / float(uResolution.y);
    offset.x *= aspectRatio;
    return offset;
}

float intersectSphere(vec3 origin, vec3 dir, Sphere sphere) {
    vec3 fromCenterToOrigin = origin - sphere.center;
    float a = dot(dir, dir);
    float b = 2.0 * dot(fromCenterToOrigin, dir);
    float c = dot(fromCenterToOrigin, fromCenterToOrigin) - sphere.radius * sphere.radius;
    float discriminant = b * b - 4.0 * a * c;

    if (discriminant < 0.0)
        return -1.0; // No intersection
    
    float sqrtDiscriminant = sqrt(discriminant);
    float nearT = (-b - sqrtDiscriminant) / (2.0 * a);
    float farT = (-b + sqrtDiscriminant) / (2.0 * a);
    
    if (nearT > 0.0)
        return nearT; // Only near intersection is valid
    else if (farT > 0.0)
        return farT;

    return -1.0; // No valid intersection
}

int closestSphere(vec3 origin, vec3 direction, out float closestT)
{
    int closestIndex = -1;
    closestT = 0.0;

    for (int i = 0; i < uNumSpheres; ++i) 
    {
        float t = intersectSphere(origin, direction, uSpheres[i]);
        if (t > 0.0 && (closestIndex == -1 || t < closestT)) 
        {
            closestT = t;
            closestIndex = i;
        }
    }

    return closestIndex;
}

float intersectPlane(vec3 origin, vec3 direction, Plane plane)
{
    float denominator = dot(plane.normal, direction);
    if (abs(denominator) < 0.000001)
        return -1.0;

    float t = dot(plane.normal, plane.point - origin) / denominator;
    return t > 0.0 ? t : -1.0;
}

void main() {
    vec2 uv = scaleUV(vUV);
    vec3 rayDir = normalize(cam.forward + uv.x * cam.right + uv.y * cam.up);

    // // /* change into your hit data type */ int hitInfo = intersectScene(cam.pos, rayDir);

    // // vec3 color = calcColor(hitInfo);

    // // // test
    // // // remove when implementing raytracer
    // // color = vec3(vUV.x, vUV.y, abs(sin(uTime)));

    // vec3 color = vec3(0.0);

    // if (uNumSpheres > 0)
    // {
    //     // float t = intersectSphere(cam.pos, rayDir, uSpheres[0]);
    //     // if (t > 0.0)
    //     //     color = vec3(1.0);
    //     int closestIndex = closestSphere(cam.pos, rayDir);
        
    //     if (closestIndex >= 0)
    //     {
    //         color = uSpheres[closestIndex].color;
    //     }
    // }

    float sphereT;
    int sphereIndex = closestSphere(cam.pos, rayDir, sphereT);
    float planeT = intersectPlane(cam.pos, rayDir, uPlane);

    vec3 color = vec3(0.0);
    vec3 hitPoint;
    vec3 normal;
    vec3 baseColor;
    bool hit = true;

    if (planeT > 0.0 && (sphereIndex < 0 || planeT < sphereT))
    {
        hitPoint = cam.pos + planeT * rayDir;
        normal = normalize(uPlane.normal);
        baseColor = checkerboardColor(uPlane.color, hitPoint);
    }
    else if (sphereIndex >= 0)
    {
        Sphere sphere = uSpheres[sphereIndex];
        hitPoint = cam.pos + sphereT * rayDir;
        normal = normalize(hitPoint - sphere.center);
        baseColor = sphere.color;
    }
    else
    {
        hit = false;
    }

    if (hit)
    {
        color = 0.1 * baseColor; // Dim ambient baseline for this test.
        vec3 viewDir = -rayDir;
        for (int i = 0; i < uNumLights; ++i)
        {
            Light light = uLights[i];
            vec3 lightDir;

            if (light.cutoff > 0.0)
            {
                vec3 toLight = light.position - hitPoint;
                if (dot(toLight, toLight) == 0.0)
                    continue;

                lightDir = normalize(toLight);

                // The cone points from the light toward the surface.
                if (dot(normalize(light.direction), -lightDir) < light.cutoff)
                    continue;
            }
            else
            {
                lightDir = normalize(-light.direction);
            }

            float diffuseAmount = max(dot(normal, lightDir), 0.0);
            color += baseColor * light.color * diffuseAmount;
            if (diffuseAmount > 0.0)
            {
                vec3 reflectedLight = reflect(-lightDir, normal);
                float alignment = max(dot(viewDir, reflectedLight), 0.0);

                if (alignment > 0.0)
                {
                    float specularAmount = pow(alignment, light.shininess);
                    color += 0.7 * light.color * specularAmount;
                }
            }
        }
    }

    vec2 fromCenter = abs(gl_FragCoord.xy - 0.5 * vec2(uResolution));

    bool horizontal = fromCenter.x <= 8.0 && fromCenter.y <= 1.0;
    bool vertical   = fromCenter.x <= 1.0 && fromCenter.y <= 8.0;

    if (horizontal || vertical)
        color = vec3(1.0);

    FragColor = vec4(color, 1.0);

    FragColor = vec4(color, 1.0);
}

