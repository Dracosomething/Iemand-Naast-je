#ifndef INPUT_LISTENER_HPP
#define INPUT_LISTENER_HPP

#include <SDL3/SDL_events.h>
#include <vector>

#include "InputType.hpp"
#include "InputEventHandler.hpp"
#include "InputListenerArgs.hpp"
#include "WatchingKey.hpp"

namespace Core::Input {
    extern bool check_if_input_event(SDL_Event* event);
 
    extern SDL_EventType get_event_type_of_input(INPUT_TYPE_t input_device);

    extern bool is_event_of_type(INPUT_TYPE_t input_device, SDL_Event* event);

    extern bool check_input_device_conditions(INPUT_TYPE_t input_device_type, watching_key_t watching_key, SDL_Event* event);

    extern bool is_input_received(SDL_Event* event, INPUT_TYPE_t input_device_type, watching_key_t watching_key = {0});

    extern void clean_listeners_up();

    extern bool handle_event(void* user_data, SDL_Event* event);

    class InputListener {
    private:
	    input_listener_args_t _args;
	    SDL_EventFilter _eventHandler;
    
    public:
	    InputListener(INPUT_TYPE_t input_type, watching_key_t watching_key, InputEventHandler event_handler);
	    ~InputListener();
    };
}

#endif
