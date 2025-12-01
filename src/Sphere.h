#pragma once
#include <glm/glm.hpp>
struct Sphere{
    public:
    glm::vec3 Position{0.0f};
    float Radius{0.5};
    glm::vec3 Albedo{1.0f,0.0f,1.0f};
    int MaterialIndex;
};