#ifndef SCENE_HPP
#define SCENE_HPP

#include "SceneData.hpp"

namespace Core::Scene {
    typedef struct scene {
	    scene_data_t data;
	    struct scene* next;
    } scene_t;
}

#endif
