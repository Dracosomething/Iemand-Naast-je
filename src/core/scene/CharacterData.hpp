#ifndef CHARACTER_DATA_HPP
#define CHARACTER_DATA_HPP

namespace Core::Scene {
    typedef struct {
	    const char* name;
	    int x;
	    int y;
	    const char* expression;
	    const char* pose;
    } character_data_t;
}

#endif
