#ifndef SCENE_DATA_HPP
#define SCENE_DATA_HPP

#include <vector>
#include <SDL3/SDL_audio.h>

namespace Core::Scene {
    typedef struct scene_data {
	dialogue_data_t dialogue_data;
	asset_data_t asset_data;	

	choices_data_t choices[4]; // null if next is not null.
	struct scene_data* next;
    } scene_data_t;
}

#endif
