#ifndef RENDERING_HPP
#define RENDERING_HPP

#include <SDL3/SDL_render.h>
#include <SDL3/SDL.h>
#include <cstdio>

namespace Core {
    void set_background(SDL_Renderer* renderer, char* path) {
	SDL_Texture* texture = SDL_LoadTexture(renderer, path);

	if (texture == nullptr) {
	    printf("Error\n");
	    return;
	}

	if (!SDL_RenderTexture(renderer, texture, nullptr, nullptr)) {
	    printf("Crash %s\n", SDL_GetError());
	    return;
	}

	SDL_RenderPresent(renderer);

	SDL_DestroyTexture(texture);
    }
}

#endif
