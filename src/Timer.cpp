#include "Timer.h"
SDL_Time Now;
SDL_Time Then;
float msPassed;
void StartTimer()
{
    Now = SDL_GetTicksNS();
    Then = Now;
}

void EndTimer()
{
    Now = SDL_GetTicksNS();
    msPassed = ((Now - Then) / SDL_NS_PER_MS);
}

float getMsPassed()
{
    return msPassed;
}
