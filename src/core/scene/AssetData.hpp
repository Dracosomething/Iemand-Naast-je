#ifndef ASSET_DATA_HPP
#define ASSET_DATA_HPP

#include <vector>
#include <SDL3/SDL_audio.h>
#include "CharacterData.hpp"

namespace Core::Scene {
    typedef struct {
	    const char* background_name;
	    std::vector<character_data_t> characters;
	    SDL_AudioSpec* background_music;
    } asset_data_t;

}

#endif
