#include "Renderer.h"
#include "Utils.h"
using namespace Utils;
Renderer::Renderer()
{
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
    int c=0;
    for (int y = 0; y < ViewportHeight; y++)
    {
        float v = y*1.0/ViewportHeight;
        for (int x = 0; x < ViewportWidth; x++, c++)
        {
            float u = x*1.0/ViewportWidth;
            auto res = CalculatePixelColor(u,v);
            frameBuffer[y*ViewportWidth + x] = res;
        }
    }

}

uint32_t Renderer::CalculatePixelColor(float u, float v)
{
    vec2 coord{u,v};
    coord = (coord*2.0f) -1.0f;
    if(hitsUnitCircle(coord)){
        return 0xff0000ff;
    }else{
        return 0xffffff00;
    }
}
