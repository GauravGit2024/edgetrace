#pragma once

#include <string>
#include "filter.hpp"
#include <nlohmann/json.hpp>

namespace edgetrace {

struct Config {
    FilterConfig filters;
};

class ConfigLoader {
private:
    bool validateConfig(const nlohmann::json& data, std::string& error);

public:
    Config load(const std::string& filepath);
};

}