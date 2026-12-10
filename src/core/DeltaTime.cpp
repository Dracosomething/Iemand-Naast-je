#include "DeltaTime.hpp"

#include <SDL3/SDL_timer.h>
#include <cstdint>
#include <cstdio>

static float sg_delta_time;
static uint64_t sg_now = SDL_GetPerformanceCounter();
static uint64_t sg_last = 0;

float Core::get_delta_time(void) {
    return sg_delta_time;
}

void Core::calculate_delta_time(void) {
    sg_last = sg_now;
    sg_now = SDL_GetPerformanceCounter();

    sg_delta_time = (float)((sg_now - sg_last) / (float)SDL_GetPerformanceFrequency());
}
