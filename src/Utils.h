#pragma once
#include <glm/glm.hpp>
#include <random>
namespace Utils {

static uint32_t ConvertToRGBA(const glm::vec4 &color) {
  uint8_t r = (uint8_t)(color.r * 255.0f);
  uint8_t g = (uint8_t)(color.g * 255.0f);
  uint8_t b = (uint8_t)(color.b * 255.0f);
  uint8_t a = (uint8_t)(color.a * 255.0f);
  uint32_t result = (a << 24) | (b << 16) | (g << 8) | (r);
  return result;
};
class Random {
public:
  static void Init() { s_RandomEngine.seed(std::random_device()()); }

  static uint32_t UInt() { return s_Distribution(s_RandomEngine); }

  static uint32_t UInt(uint32_t min, uint32_t max) {
    return min + (s_Distribution(s_RandomEngine) % (max - min + 1));
  }

  static float Float() {
    // return (float)s_Distribution(s_RandomEngine) /
    //        (float)std::numeric_limits<uint32_t>::max();
    return std::uniform_real_distribution<float>(0.0f, 1.0f)(s_RandomEngine);
  }

  static glm::vec3 Vec3() { return glm::vec3(Float(), Float(), Float()); }

  static glm::vec3 Vec3(float min, float max) {
    return glm::vec3(Float() * (max - min) + min, Float() * (max - min) + min,
                     Float() * (max - min) + min);
  }

  static glm::vec3 InUnitSphere() { return glm::normalize(Vec3(-1.0f, 1.0f)); }

private:
  static thread_local std::mt19937 s_RandomEngine;
  static inline std::uniform_int_distribution<std::mt19937::result_type>
      s_Distribution;
};
};