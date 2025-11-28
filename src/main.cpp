#include <iostream>
using std::cout;
using std::endl;
#include <SDL3/SDL.h>
// #include <SDL3/SDL_main.h>

int WINDOW_WIDTH = 1000;
int WINDOW_HEIGHT = 800;
bool gDone = false;
SDL_Renderer *gSDLRenderer;
SDL_Texture *gSDLTexture;

SDL_Window *gSDLWindow;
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
    return true;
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
    return 0;
}