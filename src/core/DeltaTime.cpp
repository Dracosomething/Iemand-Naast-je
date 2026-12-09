#include "DeltaTime.hpp"

#include <SDL3/SDL_timer.h>
#include <cstdint>

static double sg_delta_time;
static uint64_t sg_now;
static uint64_t sg_last;

double Core::get_delta_time(void) {
    return sg_delta_time;
}

void Core::calculate_delta_time(void) {
    sg_last = sg_now;
    sg_now = SDL_GetPerformanceCounter();

    sg_delta_time = (double)((sg_now - sg_last)*1000 / (double)SDL_GetPerformanceFrequency());
}
