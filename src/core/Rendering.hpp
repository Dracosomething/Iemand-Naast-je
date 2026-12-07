#ifndef RENDERING_HPP
#define RENDERING_HPP

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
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

    typedef enum {
	happy,
	sad,
	mid,
	angry
    } expression;

    typedef enum {
	normal,
	thumbs_up
    } pose;

    typedef struct {
	expression exp;
	pose pos;
	const char* nam;
	SDL_Surface surf;
    } sprite;

    char* get_expression_name(expression exp) {
	switch (exp) {
	case happy:
	    return "happy";
	case sad:
	    return "sad";
	case mid:
	    return "mid";
	case angry:
	    return "angry";
	}
    }

    char* get_pose_name(pose pos) {
	switch (pos) {
	case normal:
	    return "normal";
	case thumbs_up:
	    return "thumbs";
	}
    }

    void render_sprite(SDL_Renderer* renderer, sprite* sprit) {
	char* expression_name = get_expression_name(sprit->exp);
	char* pose_name = get_pose_name(sprit->pos);
	char* texture_path = sprintf("assets/%s/%s_%s.png", sprit->nam, expression_name, pose_name);

	if (sprit->surf != nullptr) {
	    SDL_ClearSurface(sprit->surf);
	    return;
	}

	sprit->surf = SDL_LoadPNG(texture_path);

	if (sprit->surf == nullptr) {
	    printf("Error\n");
	    return;
	}

	sprit->surf = SDL_ScaleSurface(sprit->surf, sprit->surf->w / 2, sprit->surf->h / 2, SDL_SCALEMODE_NEAREST);

	if (sprit->surf == nullptr) {
	    printf("Error\n");
	    return;
	}

	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, sprit->surf);
	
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
