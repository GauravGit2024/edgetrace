#pragma once

#include <string>
#include <iostream>
#include <nlohmann/json.hpp>

namespace edgetrace{

struct Event{
    
    std::string timestamp;
    std::string source;
    std::string level;
    std::string message;
    std::string service;

    nlohmann::json metadata;
};

}