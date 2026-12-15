#ifndef TEXT_RENDERER_HPP
#define TEXT_RENDERER_HPP

#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_time.h>
#include <cstring>
#include <cmath>

#include "scene/DialogueData.hpp"
#include "loaders/ImageLoader.hpp"
#include "DeltaTime.hpp"

#define VERY_SMALL_TEXT_SIZE 28
#define SMALL_TEXT_SIZE 30
#define NORMAL_TEXT_SIZE 32
#define NAME_TEXT_SIZE 36
#define LARGE_TEXT_SIZE 38
#define VERY_LARGE_TEXT_SIZE 44
#define NAME_BOX_BORDER_SIZE 6

using namespace Core::Scene;
using namespace Core::Loaders;

static TTF_Font* sp_font = nullptr;
static TTF_TextEngine* sp_text_engine = nullptr;
static dialogue_data_t s_current_text = {};
static SDL_Surface* sp_name_box = nullptr;
static SDL_Surface* sp_text_box = nullptr;
static SDL_Surface* sp_continue_indicator = nullptr;
static bool s_is_finished_rendering_text = false;
static bool s_should_complete_dialogue = false;

namespace Core {
    bool initialize_ttf() {
	if (!TTF_Init()) {
		printf("[ERROR] Couldn't initialize TTF: %s\n", SDL_GetError());
		return false;
	}

	if ((sp_font = TTF_OpenFont("assets/font/42dotSans.ttf", NORMAL_TEXT_SIZE)) == nullptr) {
		printf("[ERROR] Failed to open font \"assets/font/42dotSans.ttf\": %s\n", SDL_GetError());
		TTF_Quit();
		return false;
	}

	if ((sp_text_engine = TTF_CreateSurfaceTextEngine()) == nullptr) {
		printf("[ERROR] Failed to create text engine: %s\n", SDL_GetError());
		TTF_Quit();
		TTF_CloseFont(sp_font);
		return false;
	}

	return true;
    }

    void uninitialize_ttf() {
	TTF_Quit();
	TTF_CloseFont(sp_font);
	TTF_DestroySurfaceTextEngine(sp_text_engine);
    }

    bool load_assets() {
	sp_name_box = load_png("assets/NamePlate.png");
	sp_text_box = load_png("assets/TextBox.png");
	sp_continue_indicator = load_png("assets/ContinueIndicator.png");
	return sp_name_box == nullptr || sp_text_box == nullptr || sp_continue_indicator == nullptr;
    }

    void unload_assets() {
	unload_png(sp_name_box);
	unload_png(sp_text_box);
	unload_png(sp_continue_indicator);
    }

    inline void set_text(dialogue_data_t text) {
	s_current_text = text;
    }

    inline void force_text_completion() {
	s_should_complete_dialogue = true;
    }

    inline bool is_finished_with_current_dialogue() {
	return s_is_finished_rendering_text;
    }

    void render_name(SDL_Surface* surface) {
	TTF_Font* copy = TTF_CopyFont(sp_font);
	if (copy == nullptr) {
		printf("[ERROR] Couldn't copy font: %s\n", SDL_GetError());
		return;
	}
	
	if (!TTF_SetFontSize(copy, NAME_TEXT_SIZE)) {
		printf("[ERROR] Failed to change font size: %s\n", SDL_GetError());
		TTF_CloseFont(copy);
		return;
	}

	TTF_SetFontStyle(copy, TTF_STYLE_BOLD);
	
	size_t name_length = strlen(s_current_text.character);

	TTF_Text* text = TTF_CreateText(sp_text_engine, copy, s_current_text.character, name_length);
	if (text == nullptr) {
		printf("[ERROR] Failed to create TTF_Text instance for name: %s\n", SDL_GetError());
		TTF_CloseFont(copy);
		return;
	}

	if (!TTF_SetTextColor(text, 0, 0, 0, 255)) {
		printf("[ERROR] Failed to set text color of text: %s\n", SDL_GetError());
		TTF_DestroyText(text);
		TTF_CloseFont(copy);
		return;
	}

	int32_t width;
	int32_t height;
	if (!TTF_GetStringSize(copy, s_current_text.character, 0, &width, &height)) {
		printf("[ERROR] Failed to get the measured size of the string: %s\n", SDL_GetError());
		TTF_DestroyText(text);
		TTF_CloseFont(copy);
		return;
	}
	
	int32_t name_box_width = surface->w - (NAME_BOX_BORDER_SIZE * 2);

	if (width > name_box_width) {
	    float ratio = (float)width / (float)name_box_width;
	    int32_t new_size = (int32_t)std::floorf(((float)NAME_TEXT_SIZE / (float)ratio)) - 1;

	    if (!TTF_SetFontSize(copy, new_size)) {
		printf("[ERROR] Failed to change font size: %s\n", SDL_GetError());
		TTF_DestroyText(text);
		TTF_CloseFont(copy);
		return;
	    }
	    
	    if (!TTF_SetTextFont(text, copy)) {
		printf("[ERROR] Failed to change text font: %s\n", SDL_GetError());
		TTF_DestroyText(text);
		TTF_CloseFont(copy);
		return;
	    }

	    TTF_GetStringSize(copy, s_current_text.character, 0, &width, &height);
	}

	if (!TTF_DrawSurfaceText(text, NAME_BOX_BORDER_SIZE, (surface->h / 2) - (height / 2), surface)) {
		printf("[ERROR] Failed to draw text to surface: %s\n", SDL_GetError());
		TTF_DestroyText(text);
		TTF_CloseFont(copy);
		return;
	}

	TTF_DestroyText(text);
	TTF_CloseFont(copy);
    }

    int32_t get_new_character_count() {
	static float timer = 0.0f;

	timer += get_delta_time();

	int32_t new_character_count = 0;
	while (timer >= 1.025) {
	    new_character_count++;
	    timer -= 1.025;
	}

	return new_character_count;
    }

    void render_dialogue(SDL_Surface* surface) {
	int32_t new_character_count = get_new_character_count();

	TTF_Font* copy = TTF_CopyFont(sp_font);
	if (copy == nullptr) {
		printf("[ERROR] Couldn't copy font: %s\n", SDL_GetError());
		return;
	}

	TTF_Text* dialogue = TTF_CreateText(sp_text_engine, copy, "", 0);
	if (dialogue == nullptr) {
	    printf("[ERROR] Couldn't create text object: %s\n", SDL_GetError());
	    TTF_CloseFont(copy);
	    return;
	}

	if (!TTF_SetTextWrapWidth(dialogue, (int)(surface->w - 50))) {
		printf("[ERROR] Failed to set the text wrap width: %s\n", SDL_GetError());
		TTF_DestroyText(dialogue);
		TTF_CloseFont(copy);
		return;
	}

	if (!TTF_SetTextColor(dialogue, 0, 0, 0, 255)) {
		printf("[ERROR] Failed to change text collor of dialogue: %s\n", SDL_GetError());
		TTF_DestroyText(dialogue);
		TTF_CloseFont(copy);
		return;
	}

	static int32_t s_previous_text_length = 0;
	uint32_t text_data_index = 0;

	dialogue_text_t text = s_current_text.text_data[text_data_index];

	size_t text_length = strlen(text.text);

	int32_t x_offset = 26;
	int32_t y_offset = 26;

	uint32_t char_index = 0;
	int32_t current_text_length = 0;
	
	for (int32_t i = 0; (i <= new_character_count + s_previous_text_length) || s_should_complete_dialogue; i++) {
	    if (char_index == text_length) {
		char_index = 0;
		text_data_index++;
		if (text_data_index >= s_current_text.text_data.size()) {
		    s_should_complete_dialogue = false;
		    break;
		}

		text = s_current_text.text_data[text_data_index];
		text_length = strlen(text.text);

		if (!TTF_DrawSurfaceText(dialogue, x_offset, y_offset, surface)) {
		    printf("[ERROR] Failed to draw text to surface: %s\n", SDL_GetError());
		    TTF_DestroyText(dialogue);
		    TTF_CloseFont(copy);
		    return;
		}

		int32_t last_line = dialogue->num_lines - 1;
		TTF_SubString line;

		if (!TTF_GetTextSubStringForLine(dialogue, last_line, &line)) {
		    printf("[ERROR] Could not get substring from dialogue of last line: %s\n", SDL_GetError());    
		    TTF_DestroyText(dialogue);
		    TTF_CloseFont(copy);
		    return;
		}
		
		x_offset = line.rect.x + line.rect.w + x_offset;
		y_offset = line.rect.y + line.rect.h - (std::floor(y_offset / 2));

		TTF_DestroyText(dialogue);

		dialogue = TTF_CreateText(sp_text_engine, copy, "", 0);
		if (dialogue == nullptr) {
		    printf("[ERROR] Couldn't create text object: %s\n", SDL_GetError());
		    TTF_CloseFont(copy);
		    return;
		}

		if (!TTF_SetTextWrapWidth(dialogue, (int)(surface->w - 50))) {
		    printf("[ERROR] Failed to set the text wrap width: %s\n", SDL_GetError());
		    TTF_DestroyText(dialogue);
		    TTF_CloseFont(copy);
		    return;
		}

		if (!TTF_SetTextColor(dialogue, 0, 0, 0, 255)) {
		    printf("[ERROR] Failed to change text color of dialogue: %s\n", SDL_GetError()); 
		    TTF_DestroyText(dialogue);
		    TTF_CloseFont(copy);
		    return;
		}
	    }

	    char c = text.text[char_index++];
	    if (!TTF_AppendTextString(dialogue, &c, 1)) {
		printf("[ERROR] Couldn't append text to dialogue: %s\n", SDL_GetError());
		TTF_DestroyText(dialogue);
		TTF_CloseFont(copy);
		return;
	    }

	    current_text_length++;
	}

	s_previous_text_length = current_text_length;

	if (!TTF_DrawSurfaceText(dialogue, x_offset, y_offset, surface)) {
	    printf("[ERROR] Failed to draw text to surface: %s\n", SDL_GetError());
	    TTF_DestroyText(dialogue);
	    TTF_CloseFont(copy);
	    return;
	}
	
	if  (text_data_index >= s_current_text.text_data.size()) {
	    s_is_finished_rendering_text = true;
	} else {
	    s_is_finished_rendering_text = false;
	}

	TTF_DestroyText(dialogue);
	TTF_CloseFont(copy);
    }

    void render_text(SDL_Renderer* renderer, SDL_Window* window) {
	if (s_current_text.text_data.empty() && s_current_text.character == nullptr) {
	    return;
	}

	int32_t width;
	int32_t height;
	if (!SDL_GetWindowSize(window, &width, &height)) {
	    printf("[ERROR] Failed to get the window size: %s\n", SDL_GetError());
	    return;
	}

	SDL_Surface* p_name_box = SDL_CreateSurface(sp_name_box->w, sp_name_box->h, sp_name_box->format);
	if (p_name_box == nullptr) {
	    printf("[ERROR] Failed to create surface: %s\n", SDL_GetError());
	    return;
	}

	SDL_Surface* p_text_box = SDL_CreateSurface(sp_text_box->w, sp_text_box->h, sp_text_box->format);
	if (p_text_box == nullptr) {
	    printf("[ERROR] Failed to create surface: %s\n", SDL_GetError());
	    SDL_DestroySurface(p_name_box);
	    return;
	}

	if (!SDL_BlitSurface(sp_name_box, nullptr, p_name_box, nullptr)) {
	    printf("[ERROR] Failed to copy sp_name_box onto p_name_box: %s\n", SDL_GetError());
	    SDL_DestroySurface(p_text_box);
	    SDL_DestroySurface(p_name_box);
	    return;
	}

	if (!SDL_BlitSurface(sp_text_box, nullptr, p_text_box, nullptr)) {
	    printf("[ERROR] Failed to copy sp_text_box onto p_text_box: %s\n", SDL_GetError());
	    SDL_DestroySurface(p_text_box);
	    SDL_DestroySurface(p_name_box);
	    return;
	}

	render_name(p_name_box);
	render_dialogue(p_text_box);

	SDL_Texture* name_box_texture = SDL_CreateTextureFromSurface(renderer, p_name_box);
	if (name_box_texture == nullptr) {
	    printf("[ERROR] Failed to turn name_box surface into texture: %s\n", SDL_GetError());
	    SDL_DestroySurface(p_text_box);
	    SDL_DestroySurface(p_name_box);
	    return;
	}

	SDL_Texture* text_box_texture = SDL_CreateTextureFromSurface(renderer, p_text_box);
	if (text_box_texture == nullptr) {
	    printf("[ERROR] Failed to turn text_box surface into texture: %s\n", SDL_GetError());
	    SDL_DestroySurface(p_text_box);
	    SDL_DestroySurface(p_name_box);
	    SDL_DestroyTexture(name_box_texture);
	    return;
	}

	SDL_RenderClear(renderer);

	SDL_FRect text_box_pos = (SDL_FRect){ .x = ((float)width / 2) - ((float)text_box_texture->w / 2), .y = (float)(height - text_box_texture->h - 10), .w = (float)(text_box_texture->w), .h = (float)(text_box_texture->h) };
	SDL_FRect name_box_pos = (SDL_FRect){ .x = text_box_pos.x, .y = (float)(text_box_pos.y - name_box_texture->h - 15), .w = (float)(name_box_texture->w), .h = (float)(name_box_texture->h) };

	SDL_RenderTexture(renderer, text_box_texture, nullptr, &text_box_pos);
	SDL_RenderTexture(renderer, name_box_texture, nullptr, &name_box_pos);

	SDL_Texture* continue_indicator_texture = nullptr;
	if (s_is_finished_rendering_text) {
	    continue_indicator_texture = SDL_CreateTextureFromSurface(renderer, sp_continue_indicator);
	    if (continue_indicator_texture == nullptr) {
		printf("[ERROR] Failed to turn sp_continue_indicator into texture: %s\n", SDL_GetError());
		SDL_DestroyTexture(text_box_texture);
		SDL_DestroyTexture(name_box_texture);
		SDL_DestroyTexture(continue_indicator_texture);
		SDL_DestroySurface(p_text_box);
		SDL_DestroySurface(p_name_box);
		return;
	    }

	    static float movement_timer = 0.0f;    
	    movement_timer += get_delta_time();
	    
	    float current_time = movement_timer * 100.0f;
	    int32_t speed = 40; // needs to be diffisible by 2, higher means slower
	    float movement_limit = 500.0f; // larger means less movement
	    float direction = (((int32_t) current_time % (speed * 2)) >= speed) ? 1.0f : -1.0f;
	    float movement_scale = (float) ((((int32_t) current_time % speed) - (speed  / 2)) / movement_limit) * direction;

	    SDL_FRect destination = (SDL_FRect){ .x = text_box_pos.w - 40.0f, .y = (text_box_pos.y + text_box_pos.h - continue_indicator_texture->h - 30.0f) - (movement_scale * 200.0f), .w = (float) continue_indicator_texture->w, .h = (float) continue_indicator_texture->h };
	    
	    SDL_RenderTexture(renderer, continue_indicator_texture, nullptr, &destination);
	}

	SDL_RenderPresent(renderer);

	SDL_DestroyTexture(text_box_texture);
	SDL_DestroyTexture(name_box_texture);
	SDL_DestroyTexture(continue_indicator_texture);
	SDL_DestroySurface(p_text_box);
	SDL_DestroySurface(p_name_box);
    }
}

#endif
