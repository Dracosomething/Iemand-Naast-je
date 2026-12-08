#ifndef CHOICE_DATA_T
#define CHOICE_DATA_T

namespace Core::Scene {
    typedef struct scene_data scene_data_t;

    typedef struct {
	    const char* choice_text;
	    scene_data_t* target;
    } choice_data_t;
}

#endif
