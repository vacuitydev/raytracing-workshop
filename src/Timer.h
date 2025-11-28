#pragma once
#include "SDL3/SDL_timer.h"
extern SDL_Time Now;
extern SDL_Time Then;
extern float msPassed;
void StartTimer();
void EndTimer();
float getMsPassed();