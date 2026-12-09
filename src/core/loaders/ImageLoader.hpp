#ifndef IMAGE_LOADER_HPP
#define IMAGE_LOADER_HPP

#include <SDL3/SDL_surface.h>

namespace Core::Loaders {
	SDL_Surface* load_png(const char* path);

	void unload_png(SDL_Surface* surface);
}

#endif
