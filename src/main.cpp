#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>
#include <SDL3/SDL_filesystem.h>

#include "core/input/InputListener.hpp"
#include "core/ImageLoader.hpp"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include "core/DeltaTime.hpp"

#define BROWSER_FPS 0 // 0 means that it runs at the browser refresh rate
#define APP_NAME "Iemand Naast Je"
#define APP_VERSION "0.1"
#define APP_IDENTIFIER "nl.hellscodebase.iemand-naast-je"

using namespace Core::Input;
using namespace Core;

static SDL_Window* spWindow = NULL;
static SDL_Renderer* spRenderer = NULL;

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

    if (!SDL_CreateWindowAndRenderer(APP_NAME, width, height, SDL_WINDOW_FULLSCREEN, &spWindow, &spRenderer)) {
		  printf("[ERROR] Encountered error when creating window/renderer: %s\n", SDL_GetError());
		  exit(1);
    }

    if (!SDL_SetRenderLogicalPresentation(spRenderer, width, height, SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
		  printf("[ERROR] Encountered error when settimg renderer logical presentation: %s\n", SDL_GetError());
		  exit(1);
    }
}

static void mainloop(void) {
    // We check if we have a quit event and exit the game
    if (SDL_HasEvent(SDL_EVENT_QUIT)) {
		  clean_listeners_up();

#ifdef __EMSCRIPTEN__
		emscripten_cancel_main_loop();
#else
		exit(0);
#endif
    }

    // true game logic

    calculate_delta_time();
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