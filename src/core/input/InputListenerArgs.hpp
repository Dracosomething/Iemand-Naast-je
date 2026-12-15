#ifndef INPUT_LISTENER_ARGS_HPP
#define INPUT_LISTENER_ARGS_HPP

#include <cstdint>

#include "InputType.hpp"
#include "InputEventHandler.hpp"
#include "WatchingKey.hpp"

namespace Core::Input {
    typedef struct {
	    INPUT_TYPE_t input_device_type;
	    watching_key_t watching_key;
	    InputEventHandler handler;
    } input_listener_args_t;
}

#endif
