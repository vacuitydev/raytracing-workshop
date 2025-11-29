#include "Math.h"

class Renderer{

    public:
    float lastRenderTime =0;
    bool shouldRender = 0;
    int ViewportWidth =0;
    int ViewportHeight =0;
    uint32_t* frameBuffer = nullptr;
    vec3 lightDir = vec3{0,0,1};
    void setLightDir(vec3 _lightDir){
        lightDir = normalize(_lightDir);
    }
    float ambientLight = 0.1f;
    vec3 sphereColor = vec3(1,1,1);
    Renderer();
    ~Renderer();
    void Init();
    void Render();
    bool isReady(){
        return frameBuffer!=nullptr;
    }
    vec4 CalculatePixelColor(float u, float v);
    
    vec4 RaytracePerPixel(float u, float v);

};