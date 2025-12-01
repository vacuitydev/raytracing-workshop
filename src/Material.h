#include <glm/glm.hpp>
using vec3 = glm::vec3;
using vec4 = glm::vec4;
struct Material{
    public:
    vec3 Albedo;
    float Roughness{0.5};
    float Metallic{0.5};
};