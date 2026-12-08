#ifndef DIALOGUE_DATA_HPP
#define DIALOGUE_DATA_HPP

#include <vector>
#include "DialogueText.hpp"

namespace Core::Scene {
    typedef struct {
	    std::vector<dialogue_text_t> text_data;
	    const char* character;
    } dialogue_data_t;
}

#endif
