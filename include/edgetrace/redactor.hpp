#pragma once

#include "event.hpp"
#include <nlohmann/json.hpp>
#include <unordered_set>
namespace edgetrace {

class Redactor {

    private:
        void redactMetadata(const std::unordered_set<std::string>& sensitiveKeys, nlohmann::json& data);
        void redactMessage(std::string& message);
    public:
        void redact(Event& event);

};

}
