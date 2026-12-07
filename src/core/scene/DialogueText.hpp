#ifndef DIALOGUE_TEXT_T
#define DIALOUGE_TEXT_T

#include <vector>
#include <SDL3/SDL_audio.h>

namespace Core::Scene {
    typedef struct {
	const char *text;
	bool pause_sound;
	std::vector<SDL_AudioSpec*> sound_effects;
    } dialogue_text_t;
}

#endif
