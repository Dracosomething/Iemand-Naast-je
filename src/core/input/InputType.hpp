#ifndef INPUT_TYPE_HPP
#define INPUT_TYPE_HPP

namespace Core::Input {
    typedef enum {
	    INPUT_TYPE_KEYBOARD,
	    INPUT_TYPE_MOUSE,
	    INPUT_TYPE_CONTROLLER,
	    INPUT_TYPE_TOUCH,
	    INPUT_TYPE_PEN
    } INPUT_TYPE_t;
}

#endif
