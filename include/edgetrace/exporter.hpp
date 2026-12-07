#pragma once

#include "event.hpp"

namespace edgetrace{

class Exporter {
public:
    void exportEvents(
        const std::vector<edgetrace::Event>& events, 
        const std::string& filepath);
};

}