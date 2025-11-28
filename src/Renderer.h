#include "Math.h"

class Renderer{

    public:
    float lastRenderTime =0;
    bool shouldRender = 0;
    int ViewportWidth =0;
    int ViewportHeight =0;
    uint32_t* frameBuffer = nullptr;

    Renderer();
    ~Renderer();
    void Init();
    void Render();
    bool isReady(){
        return frameBuffer!=nullptr;
    }
    uint32_t CalculatePixelColor(float u, float v);


};