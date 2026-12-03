#ifndef IMAGE_LOADER_HPP
#define IMAGE_LOADER_HPP

#include <SDL3/SDL.h>
#include <SDL3/SDL_surface.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

namespace Core {	

	SDL_Surface* load_png(const char* path) {

		SDL_Surface* surface = SDL_LoadPNG(path);

		if (surface == nullptr) {
			printf("Failed to load image %s: %s\n", path, SDL_GetError());

			return nullptr;
		}

		printf("Successfully loaded image %s\n", path);

		return surface;
	}
		
	
	void unload_png(SDL_Surface* surface) {

		if (surface == nullptr) {
			printf("Failed to unload image: surface is null\n");

			return;

		}

		printf("Successfully unloaded image\n");

		SDL_DestroySurface(surface);

		return;
	}
}
#endif