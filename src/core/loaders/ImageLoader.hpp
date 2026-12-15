#ifndef IMAGE_LOADER_HPP
#define IMAGE_LOADER_HPP

namespace Core {
	SDL_Surface* load_png(const char* path);

	void unload_png(SDL_Surface* surface);
}

#endif