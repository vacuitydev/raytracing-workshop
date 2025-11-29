#include "Utils.h"

uint32_t Utils::UVPixel(float u,float v){
    uint8_t r = (uint8_t)(u * 255.0f);
    uint8_t g = (uint8_t)(v * 255.0f);
    uint8_t b = 0;
    uint8_t a = 255;
    uint32_t result = (a << 24) | (b << 16) | (g << 8) | (r);
    return result;
}

bool Utils::hitsUnitCircle(vec2 coord){
    vec3 o{0,0,2.0};
    vec3 d{coord.x,coord.y,-1.0};
    d = normalize(d);
    float radius =0.5;
    /// Discriminant
    /// (dx^2 + dy^2)t^2 + 2((oxdx+ oyby))t + (ox^2 + oy^2-r^2) = 0 for 2d
    /// at^2 + bt + c
    /// discriminant: b^2-4ac
    float a = dot(d,d);
    // float b = (o.x*d.x + o.y*d.y +o.z*d.z)*2;
    float b = (dot(o, d))*2;
    float c = dot(o,o)- (radius*radius);
    float disc = (b*b) - (4*a*c);
    return !(disc<0);    
}
uint32_t Utils::vec4ToUI32(vec4 color){
    return rgbaUI8ToUI32((uint8_t)(color.r*255), (uint8_t)(color.g*255), (uint8_t)(color.b*255), (uint8_t)(color.a*255));
};

uint32_t Utils::rgbaUI8ToUI32(uint8_t r, uint8_t g, uint8_t b, uint8_t a){
    uint32_t result = (a << 24) | (b << 16) | (g << 8) | (r);
    return result;

}