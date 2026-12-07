#pragma once

#include "event.hpp"

namespace edgetrace {

class Normalizer {
public:
    void normalize(Event& event);
};

}