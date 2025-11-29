#include "Renderer.h"
#include "Utils.h"
using namespace Utils;
Renderer::Renderer()
{
    lightDir = normalize(lightDir);
}

Renderer::~Renderer()
{
    if(frameBuffer!=nullptr)
    delete[] frameBuffer;
}

void Renderer::Init()
{
    frameBuffer = new uint32_t[ViewportWidth * ViewportHeight];

}


void Renderer::Render()
{
    lightDir = normalize(lightDir);
    sphereColor = clamp(sphereColor, vec3{0}, vec3{1});
    int c=0;
    for (int y = 0; y < ViewportHeight; y++)
    {
        float v = y*1.0/ViewportHeight;
        for (int x = 0; x < ViewportWidth; x++, c++)
        {
            float u = x*1.0/ViewportWidth;
            auto res = CalculatePixelColor(u,v);

            res = clamp(res, vec4{0}, vec4{1});
            frameBuffer[y*ViewportWidth + x] = Utils::vec4ToUI32(res);
        }
    }

}

vec4 Renderer::CalculatePixelColor(float u, float v)
{
    // vec2 coord{u,v};
    // coord = (coord*2.0f) -1.0f;
    // if(hitsUnitCircle(coord)){
    //     return 0xff0000ff;
    // }else{
    //     return 0xffffff00;
    // }
    return RaytracePerPixel(u,v);
}

vec4 Renderer::RaytracePerPixel(float u, float v)
{
    vec2 coord{u,v};
    coord = (coord*2.0f) -1.0f;
    vec3 o{0,0,1.0};
    vec3 d{coord.x,coord.y,-1.0};
    d = normalize(d);
    float radius =0.5f;
    /// Discriminant
    /// (dx^2 + dy^2)t^2 + 2((oxdx+ oyby))t + (ox^2 + oy^2-r^2) = 0 for 2d
    /// at^2 + bt + c
    /// discriminant: b^2-4ac
    float a = dot(d,d);
    // float b = (o.x*d.x + o.y*d.y +o.z*d.z)*2;
    float b = (dot(o, d))*2;
    float c = dot(o,o)- (radius*radius);
    float disc = (b*b) - (4*a*c);
    if(disc<0){
        return vec4(0,0,0,1);
    }
    /// We solve exactly where the ray hits
    /// In most cases, the ray hits twice, once to enter, once to exit. We need to get the closest one
    /// Intuitively, you'd think, "Oh! One has a minus sign, so the resulting t will always be smaller. Surely that's the closest one?"
    /// Correct.
    float t = (-b - sqrt(disc)) / (2*a);
    vec3 hitPoint = o + t*d;
    /// The hitpoint is technically the normal for now
    // hitPoint = (hitPoint*0.5f) + 0.5f;
    vec3 normal  = normalize(hitPoint);
    float incidentLightFactor =  dot(normal, lightDir);
    float ambientLightFactor = ambientLight;
    float totalLightFactor = incidentLightFactor + ambientLightFactor;
    totalLightFactor = clamp(totalLightFactor, 0.0f,1.0f);
    vec3 finalColor = sphereColor*totalLightFactor;
    return vec4(finalColor, 1);
    // return vec4(1.0,0,0,1);
    // return !(disc<0);   
    // return 0;
}
