#ifndef TEXT_RENDERER_HPP
#define TEXT_RENDERER_HPP

#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <cstring>
#include "scene/DialogueData.hpp"
#include "loaders/ImageLoader.hpp"

#define VERY_SMALL_TEXT_SIZE 8
#define SMALL_TEXT_SIZE 10
#define NORMAL_TEXT_SIZE 12
#define NAME_TEXT_SIZE 14
#define LARGE_TEXT_SIZE 18
#define VERY_LARGE_TEXT_SIZE 24

using namespace Core::Scene;

static TTF_Font* sp_font = nullptr;
static TTF_TextEngine* sp_text_engine = nullptr;
static dialogue_data_t s_current_text = {};

namespace Core {
    void initialize_ttf() {
	if (!TTF_Init()) {
		printf("[ERROR] Couldn't initialize TTF: %s\n", SDL_GetError());
		exit(1);
	}

	if ((sp_font = TTF_OpenFont("assets/font/42dotSans.ttf", 12)) == nullptr) {
		printf("[ERROR] Failed to open font \"assets/font/42dotSans.ttf\": %s\n", SDL_GetError());
		exit(1);
	}

	if ((sp_text_engine = TTF_CreateSurfaceTextEngine()) == nullptr) {
		printf("[ERROR] Failed to create text engine: %s\n", SDL_GetError());
		exit(1);
	}
    }

    void uninitialize_ttf() {
	TTF_Quit();
	TTF_DestroySurfaceTextEngine(sp_text_engine);
	TTF_CloseFont(sp_font);
    }

    inline void set_text(dialogue_data_t text) {
	sp_current_text = text;
    }

    void render_name(SDL_Surface* surface) {
	TTF_Font* copy = TTF_CopyFont(sp_font);
	if (copy == nullptr) {
		printf("[ERROR] Couldn't copy font: %s\n", SDL_GetError());
		return;
	}
	
	if (!TTF_SetFontSize(copy, NAME_TEXT_SIZE)) {
		printf("[ERROR] Failed to change font size: %s\n", SDL_GetError());
		return;
	}
	
	size_t name_length = strlen(s_current_text.character);

	TTF_Text* text = TTF_CreateText(sp_text_engine, copy, s_current_text.character, name_length);
	if (text == nullptr) {
		printf("[ERROR] Failed to create TTF_Text instance for name: %s\n", SDL_GetError());
		return;
	}

	if (!TTF_DrawSurfaceText(text, 5, 5, surface)) {
		printf("[ERROR] Failed to draw text to surface: %s\n", SDL_GetError());
		return;
	}

	TTF_DestroyText(text);
	TTF_CloseFont(copy);
    }

    void render_dialogue(SDL_Surface* surface) {
	TTF_Font* copy = TTF_CopyFont(sp_font);
	if (copy == nullptr) {
		printf("[ERROR] Couldn't copy font: %s\n", SDL_GetError());
		return;
	}

	TTF_Text* dialogue = TTF_CreateText(sp_text_engine, copy, "", 0);

	if (!TTF_SetTextWrapWidth(dialogue, (int)(surface->w - 10))) {
		printf("[ERROR] Failed to set the text wrap width: %s\n", SDL_GetError());
		return;
	}

	if (dialogue == nullptr) {
	    printf("[ERROR] Couldn't create text object: %s\n", SDL_GetError());
	    return;
	}

	for (dialogue_text_t text : s_current_text.text_data) {
	    if (!TTF_AppendTextString(dialogue, text.text, 0)) {
		printf("[ERROR] Couldn't append text to dialogue: %s\n", SDL_GetError());
		return;
	    }

	    // logic for sound
	}

	int start = surface->h - 5;

	if (!TTF_DrawSurfaceText(dialogue, 5, start, surface)) {
		printf("[ERROR] Failed to draw text to surface: %s\n", SDL_GetError());
		return;
	}
	
	TTF_DestroyText(dialogue);
	TTF_CloseFont(copy);
    }

    void render_text(SDL_Renderer* renderer, SDL_Window* window) {
	if (sp_current_text == nullptr) {
	    return;
	}

	SDL_Surface* name_box = load_png("assets/NamePlate.png");
	SDL_Surface* text_box = load_png("assets/TextBox.png");

	int width;
	int height;
	if (!SDL_GetWindowSize(window, &width, &height)) {
	    printf("[ERROR] Failed to get the window size: %s\n", SDL_GetError());
	    return;
	}

	render_name(name_box);
	render_dialogue(text_box);

	SDL_Texture* name_box_texture = SDL_CreateTextureFromSurface(renderer, name_box);
	if (name_box_texture == nullptr) {
	    printf("[ERROR] Failed to turn name_box surface into texture: %s\n", SDL_GetError());
	    return;
	}

	SDL_Texture* text_box_texture = SDL_CreateTextureFromSurface(renderer, text_box);
	if (text_box_texture == nullptr) {
	    printf("[ERROR] Failed to turn text_box surface into texture: %s\n", SDL_GetError());
	    return;
	}

	unload_png(name_box);
	unload_png(text_box);

	SDL_RenderClear(renderer);

	SDL_FRect text_box_pos = (SDL_FRect){ .x = 10, .y = 10, .w = (float)(text_box_texture->w), .h = (float)(text_box_texture->h) };
	SDL_FRect name_box_pos = (SDL_FRect){ .x = 10, .y = ((((float)height) / 2) - 50), .w = (float)(name_box_texture->w), .h = (float)(name_box_texture->h) };

	SDL_RenderTexture(renderer, text_box_texture, nullptr, &text_box_pos);
	SDL_RenderTexture(renderer, name_box_texture, nullptr, &name_box_pos);

	SDL_RenderPresent(renderer);

	SDL_DestroyTexture(text_box_texture);
	SDL_DestroyTexture(name_box_texture);
    }
}

#endif
