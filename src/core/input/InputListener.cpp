#include <SDL3/SDL_events.h>
#include <cstdint>
#include <cstdio>
#include <algorithm>
#include <vector>

#include "InputType.hpp"
#include "InputEventHandler.hpp"
#include "InputListenerArgs.hpp"
#include "WatchingKey.hpp"
#include "InputListener.hpp"

using namespace Core::Input;

static std::vector<InputListener*> sg_registered_listeners;

inline bool Core::Input::check_if_input_event(SDL_Event* event) {
    return event->type == SDL_EVENT_KEY_UP || event->type == SDL_EVENT_MOUSE_BUTTON_UP ||
	    event->type == SDL_EVENT_GAMEPAD_BUTTON_UP || event->type == SDL_EVENT_FINGER_UP ||
	    event->type == SDL_EVENT_PEN_UP;
}

SDL_EventType Core::Input::get_event_type_of_input(INPUT_TYPE_t input_device) {
    switch (input_device) {
    case INPUT_TYPE_KEYBOARD:
	    return SDL_EVENT_KEY_UP;
    case INPUT_TYPE_MOUSE:
	    return SDL_EVENT_MOUSE_BUTTON_UP;
    case INPUT_TYPE_CONTROLLER:
	    return SDL_EVENT_GAMEPAD_BUTTON_UP;
    case INPUT_TYPE_TOUCH:
	    return SDL_EVENT_FINGER_UP;
    case INPUT_TYPE_PEN:
	    return SDL_EVENT_PEN_UP;
    }
}


inline bool Core::Input::is_event_of_type(INPUT_TYPE_t input_device, SDL_Event* event) {
    SDL_EventType event_type = Core::Input::get_event_type_of_input(input_device);
	
    return event->type == event_type;
}

bool Core::Input::check_input_device_conditions(INPUT_TYPE_t input_device_type, watching_key_t watching_key, SDL_Event* event) {
    switch (input_device_type) {
    case INPUT_TYPE_KEYBOARD:
	    return (event->key.scancode == watching_key.scancode || event->key.key == watching_key.keycode) && !event->key.down;
    case INPUT_TYPE_MOUSE:
	    return event->button.button == watching_key.mouse && event->button.clicks == 1 && !event->button.down;
    case INPUT_TYPE_CONTROLLER:
	    return event->gbutton.button == watching_key.controller && !event->gbutton.down;
    case INPUT_TYPE_TOUCH:
	    return event->tfinger.pressure > 0;
    case INPUT_TYPE_PEN:
	    return !event->ptouch.down;
    }
}

bool Core::Input::is_input_received(SDL_Event* event, INPUT_TYPE_t input_device_type, watching_key_t watching_key) {
    if (!Core::Input::is_event_of_type(input_device_type, event)) {
	    return false;
    }
	 
    return Core::Input::check_input_device_conditions(input_device_type, watching_key, event);
}

inline void Core::Input::clean_listeners_up() {
    for (Core::Input::InputListener* listener : sg_registered_listeners) {
	    delete listener;
    }
}

bool Core::Input::handle_event(void* user_data, SDL_Event* event) {
    input_listener_args_t args = *((input_listener_args_t*)user_data);

    if (!Core::Input::check_if_input_event(event) || !Core::Input::is_input_received(event, args.input_device_type, args.watching_key)) {
	    return false;
    }

    args.handler();
    
    return true;
}

Core::Input::InputListener::InputListener(INPUT_TYPE_t input_type, watching_key_t watching_key, InputEventHandler handler) {
    args = (input_listener_args_t){ .input_device_type = input_type, .watching_key = watching_key, .handler = handler };
    event_handler = handle_event;

    if (SDL_AddEventWatch(event_handler, ((void*)&args))) {
	    printf("[ERROR] Couldn't add event watch. %s\n", SDL_GetError());
	    goto end;
    }

    sg_registered_listeners.push_back(this);
end:
}

Core::Input::InputListener::~InputListener() {
    SDL_RemoveEventWatch(event_handler, ((void*)&args));

    auto new_end = std::remove(sg_registered_listeners.begin(), sg_registered_listeners.end(), this);
    sg_registered_listeners.erase(new_end, sg_registered_listeners.end());
}
