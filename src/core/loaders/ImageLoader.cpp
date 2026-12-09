#include "ImageLoader.hpp"

#include <SDL3/SDL.h>
#include <SDL3/SDL_surface.h>
#include <cstdio>

SDL_Surface* Core::Loaders::load_png(const char* path) {
    SDL_Surface* surface = SDL_LoadPNG(path);

    if (surface == nullptr) {
	printf("Failed to load image %s: %s\n", path, SDL_GetError());

	return nullptr;
    }

    printf("Successfully loaded image %s\n", path);

    return surface;
}
		
	
void Core::Loaders::unload_png(SDL_Surface* surface) {
    if (surface == nullptr) {
	printf("Failed to unload image: surface is null\n");

	return;
    }

    printf("Successfully unloaded image\n");

    SDL_DestroySurface(surface);

    return;
}
