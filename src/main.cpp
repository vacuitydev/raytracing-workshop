#include <iostream>
using std::cout;
using std::endl;
#include <SDL3/SDL.h>
#include <imgui.h>
#include <backends/imgui_impl_sdl3.h>
#include <backends/imgui_impl_sdlrenderer3.h>
#include "Math.h"
// #include <SDL3/SDL_main.h>

int WINDOW_WIDTH = 1000;
int WINDOW_HEIGHT = 800;
int VIEWPORT_WIDTH = WINDOW_WIDTH*0.7;
int MENU_WIDTH = WINDOW_WIDTH-VIEWPORT_WIDTH;
bool gDone = false;
uint32_t *gFrameBuffer;

SDL_Renderer *gSDLRenderer;
SDL_Texture *gSDLTexture;

SDL_Window *gSDLWindow;
void render();
uint32_t renderPerPixel(float, float);
void renderImgui();
uint32_t UVPixel(float, float);
bool update()
{
    SDL_Event e;
    if (SDL_PollEvent(&e))
    {
        if (e.type == SDL_EVENT_QUIT)
        {
            return false;
        }
        if (e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_ESCAPE)
        {
            return false;
        }
    }
    cout << "Blitting" << endl;
    render();
    SDL_UpdateTexture(
        gSDLTexture,
        nullptr,
        gFrameBuffer,
        VIEWPORT_WIDTH * sizeof(uint32_t));

    renderImgui();
    return true;
}
void render()
{
    int c=0;
    for (int y = 0; y < WINDOW_HEIGHT; y++)
    {
        float v = y*1.0/WINDOW_HEIGHT;
        for (int x = 0; x < VIEWPORT_WIDTH; x++, c++)
        {
            float u = x*1.0/VIEWPORT_WIDTH;
            auto res = renderPerPixel(u,v);
            gFrameBuffer[y*VIEWPORT_WIDTH + x] = res;
        }
    }
}

void setupImgui()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ImGui::StyleColorsDark();
    ImGui_ImplSDL3_InitForSDLRenderer(gSDLWindow, gSDLRenderer);
    ImGui_ImplSDLRenderer3_Init(gSDLRenderer);
}

void cleanup()
{
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyTexture(gSDLTexture);
    SDL_DestroyRenderer(gSDLRenderer);
    SDL_DestroyWindow(gSDLWindow);
    delete[] gFrameBuffer;

    SDL_Quit();
}
int main()
{
    cout << "Hello world" << endl;

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        return -1;
    }

    gSDLWindow = SDL_CreateWindow("SDL3 window", WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_SetWindowResizable(gSDLWindow, true);
    gSDLRenderer = SDL_CreateRenderer(gSDLWindow, NULL);
    gSDLTexture = SDL_CreateTexture(gSDLRenderer, SDL_PIXELFORMAT_ABGR8888,
                                    SDL_TEXTUREACCESS_STREAMING, VIEWPORT_WIDTH,
                                    WINDOW_HEIGHT);

    gFrameBuffer = new uint32_t[VIEWPORT_WIDTH * WINDOW_HEIGHT];
    setupImgui();
    while (!gDone)
    {
        if (!update())
        {
            gDone = 1;
        }
        else
        {
        }
    }
    cleanup();
    return 0;
}
uint32_t UVPixel(float u,float v){
    uint8_t r = (uint8_t)(u * 255.0f);
    uint8_t g = (uint8_t)(v * 255.0f);
    uint8_t b = 0;
    uint8_t a = 255;
    uint32_t result = (a << 24) | (b << 16) | (g << 8) | (r);
    return result;
}
void renderImgui()
{
    vec2 myVector;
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

    ImGui::Columns(2, "MainColumns", true);
    ImGui::SetColumnWidth(0, VIEWPORT_WIDTH);
    ImGui::BeginChild("Image Display");
    {
        ImVec2 dimensions = ImGui::GetContentRegionAvail();
        ImGui::Image(
            (ImTextureID)(intptr_t)gSDLTexture,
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
        // ImGui::Text("%f ms", msPassed);
        // ImGui::Text("%f s", deltaTime);
        // ImGui::Checkbox("Render", &bShouldRender);

        // ImGui::Text("Frame Index %d", renderer.frameIndex);

        ImGui::Separator();
        ImGui::Text("Scene settings");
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
}
bool hitsUnitCircle(vec2);
uint32_t renderPerPixel(float u, float v){
    // return UVPixel(u,v);
    vec2 coord{u,v};
    coord = (coord*2.0f) -1.0f;
    if(hitsUnitCircle(coord)){
        return 0xff0000ff;
    }else{
        return 0xffffff00;
    }
}

uint32_t rgbaUI8ToUI32(uint8_t r, uint8_t g, uint8_t b, uint8_t a){
    uint32_t result = (a << 24) | (b << 16) | (g << 8) | (r);
    return result;

}
bool hitsUnitCircle(vec2 coord){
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