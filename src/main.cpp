#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_filesystem.h>
#include <iostream>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include "core/loaders/ImageLoader.hpp"
#include "core/DeltaTime.hpp"
#include "core/TextRenderer.hpp"

#define BROWSER_FPS 0 // 0 means that it runs at the browser refresh rate
#define APP_NAME "Iemand Naast Je"
#define APP_VERSION "0.1"
#define APP_IDENTIFIER "nl.hellscodebase.iemand-naast-je"

using namespace Core;
using namespace Core::Scene;

static SDL_Window* sp_window = nullptr;
static SDL_Renderer* sp_renderer = nullptr;

void initialize_game(void) {
    if (!SDL_SetAppMetadata(APP_NAME, APP_VERSION, APP_IDENTIFIER)) {
		printf("[ERROR] Encountered error when setting app metadata: %s\n", SDL_GetError());
		exit(1);
    }
#ifdef __EMSCRIPTEN__
    emscripten_set_window_title(APP_NAME);
#endif

    if (!SDL_Init(SDL_INIT_VIDEO)) {
		printf("[ERROR] Encountered error when setting app metadata: %s\n", SDL_GetError());
		exit(1);
    }

#ifdef __EMSCRIPTEN__
    int width;
    int height;
    emscripten_get_screen_size(&width, &height);

    if (width > 1920) {
	    width = 1920;
    }

    if (height > 1080) {
	    height = 1080;
    }
#else
    int width = 1920;
    int height = 1080;
#endif

    if (!SDL_CreateWindowAndRenderer(APP_NAME, width, height, SDL_WINDOW_FULLSCREEN, &sp_window, &sp_renderer)) {
		printf("[ERROR] Encountered error when creating window/renderer: %s\n", SDL_GetError());
		exit(1);
    }

    if (!SDL_SetRenderLogicalPresentation(sp_renderer, width, height, SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
		printf("[ERROR] Encountered error when setting renderer logical presentation: %s\n", SDL_GetError());
		exit(1);
    }

    if (!initialize_ttf() || !load_assets()) {
		exit(1);
    }

    set_text((dialogue_data_t){ .character = "Sir timothy the third sir", .text_data = { (dialogue_text_t){ .text = " Lorem ipsum dolor sit amet, consectetur adipiscing elit. Vivamus quis urna at ex commodo porta. Aenean rutrum dignissim velit, eu facilisis magna egestas quis. Mauris faucibus a ex id dictum. Donec dapibus metus in tortor tristique, eu mattis ligula ullamcorper. Morbi non luctus nulla, a tempus libero. Nulla facilisi. Vestibulum velit leo, gravida sed lacinia eget, volutpat in magna. ", .pause_sound = false }, (dialogue_text_t){ .text = "Hello, World!", .pause_sound = false }}});
}

static void mainloop(void) {
    // We check if we have a quit event and exit the game
    if (SDL_HasEvent(SDL_EVENT_QUIT)) {
		unload_assets();
		uninitialize_ttf();
#ifdef __EMSCRIPTEN__
		emscripten_cancel_main_loop();
#else
		exit(0);
#endif
    }

    // true game logic
    calculate_delta_time();
    render_text(sp_renderer, sp_window);
}

int main(int argc, char** argv) {
    initialize_game();

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(mainloop, BROWSER_FPS, true);
#else
    for (;;) { mainloop(); }
#endif

    return 0;
}
