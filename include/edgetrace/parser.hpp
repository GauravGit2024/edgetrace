#pragma once

#include <vector>
#include "event.hpp"
#include <nlohmann/json.hpp>

namespace edgetrace {

class Parser {
private:
    bool validateEventJson(const nlohmann::json& eventJson, std::string& error);

public:
    std::vector<edgetrace::Event> parse(const std::string& filepath);
};

}
