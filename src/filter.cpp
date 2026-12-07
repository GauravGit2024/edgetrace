#include "edgetrace/filter.hpp"
#include <iostream>
#include <algorithm>

namespace edgetrace {

// Set the value of the Filter class's config struct = the config struct provided as argument to the constructor of Filter class
Filter::Filter(const FilterConfig& config) : config(config) {
}

bool Filter::shouldExport(const Event& event) const {
    std::string level = event.level, 
                source = event.source,
                service = event.service;
    
    if(config.levels.size() && std::find(config.levels.begin(),config.levels.end(), level) == config.levels.end()) {
        return false;
    }

    if(config.services.size() && std::find(config.services.begin(),config.services.end(), service)
            == config.services.end())
    {
        return false;
    }

    if(config.sources.size() && std::find(config.sources.begin(),config.sources.end(), source)
            == config.sources.end())
    {
        return false;
    }

    return true;
}

}