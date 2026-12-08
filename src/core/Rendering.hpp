#ifndef RENDERING_HPP
#define RENDERING_HPP

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL.h>
#include <cstdio>
#include <vector>

namespace Core {
	typedef struct {
		SDL_Texture* background;
		std::vector<SDL_Surface*> sprites; // moet sprite classen opslaan
	} render_targets_t;

	static render_targets_t render_targets;

	// render update function
	// elke keer opnieuw renderen clear renderer
	// render buffer cleanup function

	// set background of render targets
    void set_background(SDL_Renderer* renderer, char* path) {
    	if (render_targets.background != nullptr) {
    		SDL_DestroyTexture(render_targets.background);
    	}

    	SDL_Surface* surface = SDL_LoadSurface(path);

		if (surface == nullptr) {
			printf("Could not load file at %s as surface: %s\n", path, SDL_GetError());
			return;
		}

    	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

    	if (texture == nullptr) {
    		printf("Could not convert surface to texture: %s\n", SDL_GetError());
    		return;
    	}

		render_targets.background =  texture;
		SDL_DestroySurface(surface);
		// SDL_DestroyTexture(texture);
    }

	// add new sprite to render
	SDL_Surface* add_sprite(char* path) {
    	SDL_Surface* surface = SDL_LoadSurface(path);

    	if (surface == nullptr) {
    		printf("Could not load file at %s as surface: %s\n", path, SDL_GetError());
    		return nullptr;
    	}

		render_targets.sprites.push_back(surface);
    	return surface;
    }

	void manipulate_sprite() {

    }

	void update_renderer(SDL_Renderer* renderer) {
    	SDL_RenderClear(renderer);
	    if (render_targets.background != nullptr) {
	    	if (!SDL_RenderTexture(renderer, render_targets.background, nullptr, nullptr)) {
	    		printf("Could not write texture to renderer: %s\n", SDL_GetError());
	    		return;
	    	}
	    }

    	for (SDL_Surface* sprite: render_targets.sprites) {
    		SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, sprite);
    		if (!SDL_RenderTexture(renderer, texture, nullptr, nullptr)) {
    			printf("Could not write texture to renderer: %s\n", SDL_GetError());
    			return;
    		}
    		SDL_DestroyTexture(texture);
    	}

    	SDL_RenderPresent(renderer);
    }

	void clean_buffer() {
	    if (render_targets.background != nullptr) {
	    	SDL_DestroyTexture(render_targets.background);
	    }

	    for (SDL_Surface* sprite: render_targets.sprites) {
	    	if (sprite != nullptr) {
	    		SDL_DestroySurface(sprite);
	    	}
	    }
    }
}

#endif
