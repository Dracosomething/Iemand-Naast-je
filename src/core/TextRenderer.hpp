#ifndef TEXT_RENDERER_HPP
#define TEXT_RENDERER_HPP

#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_renderer.h>
#include <SDL3/SDL_surface.h>
#include <cstring>
#include "scene/DialogueData.hpp"

#define VERY_SMALL_TEXT_SIZE 8
#define SMALL_TEXT_SIZE 10
#define NORMAL_TEXT_SIZE 12
#define NAME_TEXT_SIZE 14
#define LARGE_TEXT_SIZE 18
#define VERY_LARGE_TEXT_SIZE 24

static TTF_Font* sp_font = nullptr;
static TTF_TextEngine* sp_text_engine = nullptr;
static dialogue_data_t sp_current_text = nullptr;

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
	sp_current_Text = text;
    }

    void render_name(SDL_Surface* surface) {
	TTF_Font* copy = TTF_CopyFont(sp_font);
	if (copy == nullptr) {
		printf("[ERROR] Couldn't copy font: %s\n", SDL_GetError());
		return;
	}
	
	if (TTF_SetFontSize(copy, NAME_TEXT_SIZE)) {
		printf("[ERROR] Failed to change font size: %s\n", SDL_GetError());
		return;
	}
	
	size_t name_length = strlen(sp_current_text.character);

	TTF_Text* text = TTF_CreateText(sp_text_engine, copy, sp_current_text.character, name_length);
	if (text == nullptr) {
		printf("[ERROR] Failed to create TTF_Text instance for name: %s\n", SDL_GetError());
		return;
	}

	if (!TTF_DrawSurfaceText(text, 0, 0, surface)) {
		printf("[ERROR] Failed to draw text to surface: %s\n", SDL_GetError());
		return;
	}
    }

    void render_text(SDL_Renderer* renderer, SDL_Surface* surface) {
	
    }
}

#endif
