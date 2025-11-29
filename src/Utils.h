#pragma once
#include <cstdint>
#include "Math.h"
namespace Utils{
    uint32_t UVPixel(float, float);
    bool hitsUnitCircle(vec2);
    uint32_t vec4ToUI32(vec4);
    uint32_t rgbaUI8ToUI32(uint8_t r, uint8_t g, uint8_t b, uint8_t a);
}