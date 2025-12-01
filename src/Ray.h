#include <glm/vec3.hpp>
struct Ray{
    using vec3 = glm::vec3;
    glm::vec3 Origin;
    glm::vec3 Direction;
    Ray(){
        
    }
    Ray(vec3 origin, vec3 direction):Origin(origin), Direction(direction){

    }
};