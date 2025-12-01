#define TRACY_VERBOSE 1

#include <SDL3/SDL_timer.h>
#include <exception>
#include <math.h>
#include <memory>
#include <stdlib.h>
#include <string.h>
#ifdef __EMSCRIPTEN__
#include <emscripten/emscripten.h>
#endif
#include "Renderer.h"
#include "Camera.h"
#include "Scene.h"

#include "SDL3/SDL.h"
#include "SDL3/SDL_main.h"
#include "SDL3/SDL_gpu.h"
#include "imgui.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlrenderer3.h"
#include <glm/gtc/type_ptr.hpp>
int *gFrameBuffer;
SDL_Window *gSDLWindow;
SDL_Renderer *gSDLRenderer;
SDL_Texture *gSDLTexture;
SDL_GPUDevice *gGPU_Device;
static int gDone;
int WINDOW_WIDTH = 1000*1.5;
int WINDOW_HEIGHT = 800*1.5;
Renderer renderer;
Camera camera{
    45,
    0.1,
    100};
Scene scene;

bool show_demo_window = true;
bool show_another_window = false;
int OneShotSamples = 1;
ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);
SDL_Time LAST;
SDL_Time NOW;
bool bShouldRender = true;
bool update()
{
  NOW = SDL_GetTicksNS();
  float msPassed = ((NOW - LAST) / SDL_NS_PER_MS);
  float deltaTime = msPassed / 1000;
  Sphere &sphereA = scene.Spheres[0];
  SDL_Event e;
  if (SDL_PollEvent(&e))
  {
    ImGui_ImplSDL3_ProcessEvent(&e);
    if (e.type == SDL_EVENT_QUIT)
    {
      renderer.stop = true;
      return false;
    }
    if (e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_ESCAPE)
    {
        renderer.stop = true;
        
      return false;
    }
    if (e.type == SDL_EVENT_WINDOW_RESIZED)
    {
      int w, h;
      SDL_GetWindowSize(gSDLWindow, &w, &h);
      WINDOW_HEIGHT = h;
      WINDOW_WIDTH = w;
      SDL_DestroyTexture(gSDLTexture);
      gSDLTexture = SDL_CreateTexture(gSDLRenderer, SDL_PIXELFORMAT_ABGR8888,
                                      SDL_TEXTUREACCESS_STREAMING, WINDOW_WIDTH,
                                      WINDOW_HEIGHT);
      renderer.Resize(w, h);
      camera.Resize(w, h);
    }
  }

  camera.OnUpdate(deltaTime, e);
  if(camera.CameraMovedLastFrame){
    renderer.ResetAccumulation();
  }
  if (renderer.ReadyToRender() && bShouldRender && !renderer.CurrentlyRendering)
  {
    renderer.RenderScene(SDL_GetTicks(), camera, scene);
    // SDL_UpdateTexture(
    //     gSDLTexture,
    //     nullptr,
    //     renderer.frameBuffer,
    //     renderer.ViewportWidth * sizeof(uint32_t));
  }
  ImGui_ImplSDLRenderer3_NewFrame();
  ImGui_ImplSDL3_NewFrame();
  ImGui::NewFrame();

  ImGui::SetNextWindowPos(ImVec2(0, 0));
  ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
  ImGui::Begin("MainWindow", nullptr,
               ImGuiWindowFlags_NoTitleBar |
                   ImGuiWindowFlags_NoResize |
                   ImGuiWindowFlags_NoMove |
                   ImGuiWindowFlags_NoCollapse);

  // Create columns with a movable splitter
  ImGui::Columns(2, "MainColumns", true); // true = border

  // First column (Image)
  ImGui::SetColumnWidth(0, ImGui::GetIO().DisplaySize.x * 0.7f); // 70% width
  ImGui::BeginChild("Image Display");
  {
    ImVec2 dimensions = ImGui::GetContentRegionAvail();
    if (renderer.Resize((int)dimensions.x, (int)dimensions.y))
    {
    };
    camera.Resize((int)dimensions.x, (int)dimensions.y);
    ImGui::Image(
        (ImTextureID)(intptr_t)renderer.texture,
        ImGui::GetContentRegionAvail(),
        ImVec2(0, 1),
        ImVec2(1, 0));
  }
  ImGui::EndChild();

  ImGui::NextColumn();

  // Second column (Settings)
  ImGui::BeginChild("SettingsColumn");
  {
    ImGui::Text("Settings Panel");
    ImGui::Separator();
    ImGui::Text("Render time");
    ImGui::Text("%f ms", msPassed);
    ImGui::Text("%f s", deltaTime);
    ImGui::Text("Camera Position");
    ImGui::Text("x: %.2f, y:%.2f, z:%.2f", camera.GetPosition().x, camera.GetPosition().y, camera.GetPosition().z);
    ImGui::Text("Camera Forwards");
    ImGui::Text("x: %.2f, y:%.2f, z:%.2f", camera.GetDirection().x, camera.GetDirection().y, camera.GetDirection().z);
    ImGui::InputInt("Bounces", &renderer.Bounces, 1);
    // Add more settings as needed...
    ImGui::Checkbox("Render", &bShouldRender);
    ImGui::DragInt("Samples", &OneShotSamples, 1, 1);
    if (ImGui::Button("Oneshot"))
    {
      if (renderer.ReadyToRender())
      {
        for (int renderCount = 0; renderCount <= OneShotSamples; renderCount++)
        {
          renderer.RenderScene(SDL_GetTicks(), camera, scene);
        }
      }
    }
    if (ImGui::Button("Reaccumulate"))
    {
      renderer.ResetAccumulation();
    }
    ImGui::Checkbox("Accumulate", &renderer.m_Settings.Accumulate);
    ImGui::Text("Frame Index %d", renderer.frameIndex);

    int id = 0;
    ImGui::Separator();
    ImGui::Text("Scene settings");
    ImGui::Text("Sphere settings");
    for (size_t i = 0; i < scene.Spheres.size(); i++)
    {

      ImGui::PushID(id);
      id++;
      
      ImGui::Text("Sphere %ld", i + 1);
      ImGui::DragFloat3("Sphere position", glm::value_ptr(scene.Spheres[i].Position), 0.1f);
      ImGui::DragFloat("Sphere radius", &scene.Spheres[i].Radius, 0.1f);
      ImGui::ColorEdit3("Albedo", glm::value_ptr(scene.Spheres[i].Albedo));
      ImGui::Separator();
      ImGui::PopID();
    }
    ImGui::Text("Material settings");
    for (size_t i = 0; i < scene.Materials.size(); i++)
    {

      ImGui::PushID(id);
      id++;
      ImGui::Text("Material %ld", i + 1);
      ImGui::ColorEdit3("Albedo", glm::value_ptr(scene.Materials[i].Albedo));
      ImGui::DragFloat("Roughness", &scene.Materials[i].Roughness, 0.1f, 0, 1);
      ImGui::DragFloat("Metallic", &scene.Materials[i].Metallic, 0.1f, 0, 1);

      ImGui::Separator();
      ImGui::PopID();
    }
  }
  ImGui::EndChild();

  ImGui::Columns(1); // Reset columns
  ImGui::End();      // End main window
  ImGui::PopStyleVar();

  // ImGui::End();
  // 1. Show the big demo window (Most of the sample code is in ImGui::ShowDemoWindow()! You can browse its code to learn more about Dear ImGui!).
  // Rendering
  ImGui::Render();
  SDL_SetRenderScale(gSDLRenderer, ImGui::GetIO().DisplayFramebufferScale.x, ImGui::GetIO().DisplayFramebufferScale.y);
  // SDL_SetRenderDrawColorFloat(gSDLRenderer, clear_color.x, clear_color.y, clear_color.z, clear_color.w);
  SDL_RenderClear(gSDLRenderer);
  ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), gSDLRenderer);
  SDL_RenderPresent(gSDLRenderer);
  LAST = NOW;
  return true;
}
void Cleanup();
void render(Uint64 aTicks)
{
  for (int i = 0, c = 0; i < WINDOW_HEIGHT; i++)
  {
    for (int j = 0; j < WINDOW_WIDTH; j++, c++)
    {
      gFrameBuffer[c] = (int)(i * i + j * j + aTicks) | 0xff000000;
    }
  }
}

void loop() {}

int main(int argc, char **argv)
{
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
  {
    return -1;
  }

  gFrameBuffer = new int[WINDOW_WIDTH * WINDOW_HEIGHT];
  gSDLWindow = SDL_CreateWindow("SDL3 window", WINDOW_WIDTH, WINDOW_HEIGHT, 0);
  SDL_SetWindowResizable(gSDLWindow, true);
  // Create GPU Device
  gGPU_Device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_METALLIB, true, nullptr);
  if (gGPU_Device == nullptr)
  {
    printf("Error: SDL_CreateGPUDevice(): %s\n", SDL_GetError());
    return -1;
  }

  // Claim window for GPU Device
  // if (!SDL_ClaimWindowForGPUDevice(gGPU_Device, gSDLWindow))
  // {
  //   printf("Error: SDL_ClaimWindowForGPUDevice(): %s\n", SDL_GetError());
  //   return -1;
  // }
  // SDL_SetGPUSwapchainParameters(gGPU_Device, gSDLWindow, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, SDL_GPU_PRESENTMODE_IMMEDIATE);

  // Setup Dear ImGui context
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls

  io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad; // Enable Gamepad Controls
  // io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;    // Enable Docking
  // Setup Dear ImGui style
  ImGui::StyleColorsDark();
  // ImGui::StyleColorsLight();

  // Setup Platform/Renderer backends

  gSDLRenderer = SDL_CreateRenderer(gSDLWindow, NULL);
  //  SDL_Renderer* renderer = SDL_CreateRenderer(
  //       window,
  //       -1,
  //       SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
  //   );
  gSDLTexture = SDL_CreateTexture(gSDLRenderer, SDL_PIXELFORMAT_ABGR8888,
                                  SDL_TEXTUREACCESS_STREAMING, WINDOW_WIDTH,
                                  WINDOW_HEIGHT);
  ImGui_ImplSDL3_InitForSDLRenderer(gSDLWindow, gSDLRenderer);
  ImGui_ImplSDLRenderer3_Init(gSDLRenderer);
  // if (!gFrameBuffer || !gSDLWindow || !gSDLRenderer || !gSDLTexture)
  //   return -1;
  renderer.SetRenderer(gSDLRenderer);

  scene.Spheres.push_back(
      {{0.5f,
        0,
        0},
       0.4,
       {0.5,
        0.1,
        0.1},
       0});
  scene.Spheres.push_back(
    {
      {
        -1.5f,
        0,
        0
      },
      {0.9},
      {
        0.1,
        0.5,
        0.1
      },
      1
    }
  );
  scene.Spheres.push_back(
      {{0.0f,
        -100.7f,
        0},
       {100},
       {0.5,
        0.5,
        0.5},
       2});

  scene.Materials.push_back(
      {{.5f,
        .1f,
        .3f},
       {0.1},
       {0.5}});
  scene.Materials.push_back(
      {{.1f,
        .3f,
        .5f},
       {0.1},
       {0.8}});
  scene.Materials.push_back(
      {{.5f,
        .5f,
        .5f},
       {0.1},
       {0.9}});
  gDone = 0;
#ifdef __EMSCRIPTEN__
  emscripten_set_main_loop(loop, 0, 1);
#else
  while (!gDone)
  {
    if (!update())
    {
      gDone = 1;
#ifdef __EMSCRIPTEN__
      emscripten_cancel_main_loop();
#endif
    }
    else
    {
    }
  }
#endif

  ImGui_ImplSDLRenderer3_Shutdown();
  ImGui_ImplSDL3_Shutdown();
  ImGui::DestroyContext();

  Cleanup();
  return 0;
}
void Cleanup(){

  if (gGPU_Device)
  {
    SDL_DestroyGPUDevice(gGPU_Device);
    gGPU_Device = nullptr;
  }
  SDL_DestroyTexture(gSDLTexture);
  SDL_DestroyRenderer(gSDLRenderer);
  SDL_DestroyWindow(gSDLWindow);
  SDL_Quit();
}