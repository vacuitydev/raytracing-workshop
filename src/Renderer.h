#include "glm/vec3.hpp"
#include "glm/vec4.hpp"
#include <algorithm>
#include <execution>
#include <iostream>

#include "Camera.h"
#include "Ray.h"
#include "SDL3/SDL.h"
#include "SDL3/SDL_gpu.h"
#include "Scene.h"
#include "glm/geometric.hpp"
#include <chrono>
#include <glm/gtc/random.hpp>
#include <limits>
#include "Utils.h"


class Renderer {
  using vec3 = glm::vec3;
  using vec4 = glm::vec4;

public:
  struct Settings {
    bool Accumulate = false;
  };
  Settings m_Settings;
  struct HitPayload {
    float HitDistance;
    vec3 WorldPosition;
    vec3 WorldNormal;
    uint32_t ObjectIndex;
  };
  bool CurrentlyRendering = false;
  int Bounces = 2;
  float Multiplier = 1;
  vec3 skyColor = vec3(0.6, 0.7, 0.9);

  int ViewportHeight = -1;
  int ViewportWidth = -1;
  float aspect_ratio = 0.0f;
  float timeToRender = 0.0f;

  glm::vec3 lightDirection{-1, -1, -1};
  std::chrono::high_resolution_clock::duration renderDuration;
  SDL_Texture *texture;
  uint32_t *frameBuffer;
  vec4 *accumulationBuffer;
  int frameIndex = 1;
  void CheckDimensions() {
    if (ViewportWidth == -1 || ViewportHeight == -1) {
      throw("Viewport dimensions not initialized");
    }
  }
  bool ValidateMaterials() {
    if (m_ActiveScene == nullptr) {
      return true;
    }
    for (const Sphere &sphere : m_ActiveScene->Spheres) {
      if (sphere.MaterialIndex >= m_ActiveScene->Materials.size()) {
        SDL_LogWarn(0, "Sphere of radius %.2f has material %d out of bounds",
                    sphere.Radius, sphere.MaterialIndex);
        return false;
      }
    }
    return true;
  }
  bool ReadyToRender() { return ViewportHeight != -1 && ViewportWidth != -1; }
  bool stop = false;
  SDL_Renderer *renderer;
  void SetRenderer(SDL_Renderer *renderer) { this->renderer = renderer; }
  bool Resize(int newWidth, int newHeight) {
    if (newWidth == ViewportWidth && newHeight == ViewportHeight &&
        texture != nullptr) {
      return false;
    }
    ViewportWidth = newWidth;
    ViewportHeight = newHeight;
    aspect_ratio = ((float)ViewportWidth) / (float)ViewportHeight;
    if (this->texture != nullptr) {
      SDL_DestroyTexture(this->texture);
    }
    lightDirection = glm::normalize(lightDirection);

    this->texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ABGR8888,
                                      SDL_TEXTUREACCESS_STREAMING,
                                      ViewportWidth, ViewportHeight);
    std::cout << "Resizing to " << newWidth << ", " << newHeight
              << " aspect: " << aspect_ratio << "\n";
    delete[] frameBuffer;
    frameBuffer = new uint32_t[(ViewportWidth) * (ViewportHeight)];
    delete[] accumulationBuffer;
    accumulationBuffer = new vec4[(ViewportWidth) * (ViewportHeight)];
    frameIndex = 1;
    rows.resize(ViewportHeight);
    for (int i = 0; i < rows.size(); i++) {
      rows[i] = i;
    }
    cols.resize(ViewportWidth);
    for (int i = 0; i < cols.size(); i++) {
      cols[i] = i;
    }
    return true;
  }
  void ResetAccumulation() {
    frameIndex = 1;
    memset(accumulationBuffer, 0,
           ViewportHeight * ViewportWidth * sizeof(vec4));
  }
  void RenderScene(float aTicks, const Camera &camera, const Scene &scene) {
    CurrentlyRendering = true;
    this->m_ActiveCamera = &camera;
    this->m_ActiveScene = &scene;
    if (!ValidateMaterials()) {
      return;
    }
    if (frameIndex == 1) {
      memset(accumulationBuffer, 0,
             ViewportHeight * ViewportWidth * sizeof(vec4));
    }
    // const std::vector<glm::vec3> &rayDirections = camera.GetRayDirections();
    // std::cout<<"Width: "<<ViewportWidth << " Height: "<<
    // ViewportHeight<<"\n";
    printOnce = true;

    auto start = std::chrono::high_resolution_clock::now();
#define MT 1
#if MT
    std::for_each(
        std::execution::par, rows.begin(), rows.end(), [this](uint32_t row) {
          std::for_each(
              std::execution::par, cols.begin(), cols.end(),
              [this, row](uint32_t col) {
                // Ray ray;
                // ray.Origin = m_ActiveCamera->GetPosition();
                // ray.Direction =
                // m_ActiveCamera->GetRayDirections()[col+row*ViewportWidth];
                // const Scene& scene = *m_ActiveScene; glm::vec4 outputColor =
                // TraceRayInScene(ray, scene);

                vec4 outputColor = PerPixel(col, row);
                accumulationBuffer[col + row * ViewportWidth] += outputColor;
                vec4 accumulatedColor =
                    accumulationBuffer[col + row * ViewportWidth];
                accumulatedColor /= (float)frameIndex;
                accumulatedColor =
                    glm::clamp(accumulatedColor, glm::vec4(0), glm::vec4(1));
                uint32_t output = Utils::ConvertToRGBA(accumulatedColor);
                frameBuffer[col + row * ViewportWidth] = output;
              });
        });
#else
    for (int row = 0; row < ViewportHeight; row++) {
      for (int col = 0; col < ViewportWidth; col++) {

        // Ray ray;
        // ray.Origin = m_ActiveCamera->GetPosition();
        // ray.Direction =
        // m_ActiveCamera->GetRayDirections()[col+row*ViewportWidth]; const
        // Scene& scene = *m_ActiveScene; glm::vec4 outputColor =
        // TraceRayInScene(ray, scene);
        if(stop==true){
          return;
        }
        vec4 outputColor = PerPixel(col, row);
        outputColor = glm::clamp(outputColor, glm::vec4(0), glm::vec4(1));
        accumulationBuffer[col + row * ViewportWidth] += outputColor;
        vec4 accumulatedColor = accumulationBuffer[col + row * ViewportWidth];
        accumulatedColor /= (float)frameIndex;
        uint32_t output = Utils::ConvertToRGBA(accumulatedColor);
        frameBuffer[col + row * ViewportWidth] = output;
      }
    }
#endif
    if (m_Settings.Accumulate) {
      frameIndex += 1;
    } else {
      frameIndex = 1;
    }
    // auto end = std::chrono::high_resolution_clock::now();
    // std::chrono::duration<float, std::milli> duration = end - start;
    // timeToRender = (duration.count());
    SDL_UpdateTexture(this->texture, nullptr, frameBuffer,
                      ViewportWidth * sizeof(uint32_t));
    // std::cout << "Time taken: " << duration.count() << " ms" << std::endl;
    CurrentlyRendering = false;
  }
  bool printOnce = false;
  glm::vec4 TraceRayInScene(const Ray &ray, const Scene &scene) {
    auto ray_direction = ray.Direction;
    auto ray_origin = ray.Origin;
    // if (printOnce)
    // {
    //   SDL_Log("Sphere radius inside renderer %.2f", sphere.Radius);
    //   printOnce = false;
    // }
    float closestT = std::numeric_limits<float>::max();
    int closestSphereIndex = -1;
    for (int i = 0; i < scene.Spheres.size(); i++) {
      if(stop==true){
          return vec4{0,0,0,1};
        }
      /// Find intersection
      /// Compare to last closest
      const Sphere& sphere = scene.Spheres[i];
      const float& radius = sphere.Radius;
      ray_origin = ray_origin - sphere.Position;

      float a = glm::dot(ray_direction, ray_direction);
      float b = 2.0f * glm::dot(ray_origin, ray_direction);
      float c = glm::dot(ray_origin, ray_origin) - radius * radius;
      /*
          Discriminant
          b^2 - 4ac
      */
      float disc = b * b - 4 * a * c;
      if (disc >= 0.0f) {
        // float t0 = (-b+ disc)/(2*a);
        float t1 = (-b - glm::sqrt(disc)) / (2.0f * a);
        if (t1 < 0) {
          continue;
        } else {
          if (t1 < closestT) {
            closestT = t1;
            closestSphereIndex = i;
          }
        }
      }
    }
    if (closestSphereIndex == -1) {
      return glm::vec4{0, 0, 0, 1};
    }
    const Sphere &closestSphere = scene.Spheres[closestSphereIndex];
    ray_origin = ray.Origin - closestSphere.Position;
    glm::vec3 intersectionPoint = ray_origin + (closestT)*ray_direction;
    glm::vec3 normalAtIntersection = glm::normalize(intersectionPoint);
    // normalAtIntersection = glm::normalize(normalAtIntersection);
    float lightFactor =
        glm::max(glm::dot(normalAtIntersection, (-lightDirection)), 0.0f);
    glm::vec3 phongColor = closestSphere.Albedo * lightFactor;
    // We can solve for t
    return glm::vec4(phongColor, 1.0f);
  };

  vec4 PerPixel(uint32_t x, uint32_t y) {
    // return {x*1.0f/ViewportWidth,y*1.0f/ViewportHeight, 0,1};
    Ray ray(m_ActiveCamera->GetPosition(), m_ActiveCamera->GetRayDirections()[x + y * ViewportWidth]);
    // ray.Origin = m_ActiveCamera->GetPosition();
    // ray.Direction = m_ActiveCamera->GetRayDirections()[x + y * ViewportWidth];
    vec3 color{0, 0, 0};
    float currentMultiplier = Multiplier;

    for (int i = 0; i < Bounces; i++) {
      // if(stop==true){
      //     return vec4{0,0,0,1};
      //   }
      HitPayload traceResult = TraceRay(ray);
      if (traceResult.ObjectIndex == UINT32_MAX) {
        color += skyColor * currentMultiplier;
        break;
      }
      float lightFactor =
          glm::max(glm::dot(traceResult.WorldNormal, (-lightDirection)), 0.0f);
      const Sphere &sphere = m_ActiveScene->Spheres[traceResult.ObjectIndex];
      const Material &material = m_ActiveScene->Materials[sphere.MaterialIndex];
      glm::vec3 phongColor = material.Albedo * lightFactor;
      color += phongColor * currentMultiplier;
      currentMultiplier *= 0.5f;
      if (currentMultiplier < 0.1) {
        break;
      }
      /// Shadow bias
      ray.Origin =
          traceResult.WorldPosition + (traceResult.WorldNormal * 0.0001f);
      // vec3 reflectionOffsetDirection = glm::ballRand(0.5f);
      // vec3 reflectionOffsetDirection = vec3(0.5f);
      // vec3 reflectionOffsetDirection = glm::sphericalRand(0.5f);
      vec3 reflectionOffsetDirection = Utils::Random::Vec3(-0.5f,0.5f);
      // SDL_Log("ReflectionOffsetDirection: %f, %f, %f", reflectionOffsetDirection.x,reflectionOffsetDirection.y, reflectionOffsetDirection.z);
      vec3 reflected = glm::reflect(
          ray.Direction, traceResult.WorldNormal +
                             (reflectionOffsetDirection * material.Roughness));
      ray.Direction = reflected;
    }
    return glm::vec4(color, 1.0f);
  };
  HitPayload TraceRay(const Ray &ray) {
    // auto ray_direction = ray.Direction;
    // auto ray_origin = ray.Origin;

    float closestT = std::numeric_limits<float>::max();
    int closestSphereIndex = -1;
    for (int i = 0; i < m_ActiveScene->Spheres.size(); i++) {
      /// Find intersection
      /// Compare to last closest
      // if(stop==true){
      //     return {};
      //   }
      const Sphere &sphere = m_ActiveScene->Spheres[i];
      float radius = sphere.Radius;
      const vec3 traceRayOrigin = ray.Origin - sphere.Position;

      float a = glm::dot(ray.Direction, ray.Direction);
      // float a = 1;

      float b = 2.0f * glm::dot(traceRayOrigin, ray.Direction);
      float c = glm::dot(traceRayOrigin, traceRayOrigin) - radius * radius;
      /*
          Discriminant
          b^2 - 4ac
      */
      float disc = b * b - 4 * a * c;
      if (disc > 0.0f) {
        // float t0 = (-b+ disc)/(2*a);
        float t1 = (-b - glm::sqrt(disc)) / (2.0f * a);
        if (t1 < 0) {
          continue;
        } else {
          if (t1 < closestT) {
            closestT = t1;
            closestSphereIndex = i;
          }
        }
      }
    }
    if (closestSphereIndex == -1) {
      return Miss(ray);
    }

    return ClosestHit(ray, closestT, closestSphereIndex);
  };
  HitPayload ClosestHit(const Ray &ray, float hitDistance,
                        uint32_t objectIndex) {
    HitPayload payload;
    const Sphere &closestSphere = m_ActiveScene->Spheres[objectIndex];
    /// Moved view instead of applying world space transformations
    const vec3 offset_origin = ray.Origin - closestSphere.Position;
    const vec3 &ray_direction = ray.Direction;
    /// This is in view space
    glm::vec3 intersectionPoint = offset_origin + (hitDistance)*ray_direction;
    /// Normal also in view space
    const glm::vec3 normalAtIntersection = glm::normalize(intersectionPoint);

    // intersectionPoint = intersectionPoint + closestSphere.Position;
    // if(printOnce){
    //   SDL_Log("Returning at least one hit");
    //   printOnce = false;
    // }
    payload.HitDistance = hitDistance;
    payload.ObjectIndex = objectIndex;
    payload.WorldNormal = normalAtIntersection;
    payload.WorldPosition = intersectionPoint + closestSphere.Position;
    return payload;
  };
  HitPayload Miss(const Ray &ray) {
    HitPayload payload;
    payload.HitDistance = -1.0f;
    payload.ObjectIndex = UINT32_MAX;
    return payload;
  };
  glm::vec4 UVTest(float u, float v) {
    // u = u * aspect_ratio;
    float x = (2.0f * u - 1.0f); // x ∈ [-1, 1]
    float y = (1.0f - 2.0f * v);
    x = x * aspect_ratio;

    uint8_t r = (uint8_t)(u * 255.0f);
    uint8_t g = (uint8_t)(v * 255.0f);
    return glm::vec4{u, v, 0.0f, 1.0f};

    /*
      (bx^2 + by^2)t^2 + (2(axbx +ayby))t + (ax^2 + ay^2 -r^2) = 0

      a = ray origin
      b = ray direction
      r = radius
      t = hit distance
    */
  }
  ~Renderer() {
    delete[] frameBuffer;
    delete[] accumulationBuffer;
    SDL_DestroyTexture(this->texture);
  }

private:
  const Scene *m_ActiveScene;
  std::vector<uint32_t> rows, cols;
  vec3* rayDirections;
  vec3 position;
  const Camera *m_ActiveCamera;
};