#ifndef WATCHING_KEY_HPP
#define WATCHING_KEY_HPP

#include <cstdint>

namespace Core::Input {
    typedef union {
	    int32_t scancode;
	    uint8_t controller;
	    uint8_t mouse;
	    uint32_t keycode;
	    bool no_code;
    } watching_key_t;
}

#endif
