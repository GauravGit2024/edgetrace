#include "edgetrace/config.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <vector>
#include <string>

using json = nlohmann::json;

namespace edgetrace {

bool ConfigLoader::validateConfig(const nlohmann::json& data, std::string& error) {

    // Root must be a JSON object
    if (!data.is_object()) {
        error = "Root is not a JSON object. \n";
        return false;
    }

    // Filters must be an object and must exist
    if (!data.contains("filters") || !data["filters"].is_object()) {
        error = "Filters are not an object or don't exist.\n";
        return false;
    }

    // Required fields must exist and be an array
    const auto& filters = data["filters"];

    std::vector<std::string> fields = {
        "levels", "services", "sources"
    };

    for (auto const& field : fields) {
        if (!filters.contains(field) || !filters[field].is_array()) {
            error = "Field missing or field not an array: " + field;
            return false;
        }
    }

    // Every array element must be a string
    for (const auto& field : fields) {
        for (const auto& value : filters[field]) {
            if (!value.is_string()) {
                error = "Not a string: " + field + " -> " + value.dump();
                return false;
            }
        }
    }

    // Log levels must belong to the supported set
    const std::vector<std::string> validLevels = {
        "INFO", "DEBUG", "WARN", "ERROR"
    };

    for (const auto& level : filters["levels"]) {
        std::string value = level.get<std::string>();

        if (std::find(validLevels.begin(), validLevels.end(), value)
            == validLevels.end()) {
            error = "Log level: " + value + " not supported.";
            return false;
        }
    }

    return true;
}

Config ConfigLoader::load(const std::string& filepath) {
    
    Config configs;
    std::ifstream jsonInFile(filepath);
    if (jsonInFile.is_open()) {
        json data = json::parse(jsonInFile);

        std::string error;
        if (!validateConfig(data, error)) {
            throw std::runtime_error("Invalid configuration: " + error);
        }
        for (const auto& level : data["filters"]["levels"]) {
            configs.filters.levels.push_back(level.get<std::string>());
        }
        for (const auto& service : data["filters"]["services"]) {
            configs.filters.services.push_back(service.get<std::string>());
        }
        for (const auto& source : data["filters"]["sources"]) {
            configs.filters.sources.push_back(source.get<std::string>());
        }
    }   
    else {
        throw std::runtime_error("Unable to open config file: " + filepath);
    } 
    return configs;
}

}