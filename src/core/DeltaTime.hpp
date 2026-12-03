#ifndef DELTA_TIME_HPP
#define DELTA_TIME_HPP

#include <SDL3/SDL_timer.h>
#include <cstdint>

namespace Core {
    static double sg_delta_time;
    static uint64_t sg_now;
    static uint64_t sg_last; 

    double get_delta_time(void) {
	    return sg_delta_time;
    }

    void calculate_delta_time(void) {
	    sg_last = sg_now;
	    sg_now = SDL_GetPerformanceCounter();

	    sg_delta_time = (double)((NOW - LAST)*1000 / (double)SDL_GetPerformanceFrequency());
    }
}

#endif
