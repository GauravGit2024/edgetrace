#include "edgetrace/normalizer.hpp"

#include <algorithm>
#include <cctype>
#include <string>

namespace edgetrace {

void Normalizer::normalize(Event& event) {

    // Convert log level to uppercase
    std::transform(
        event.level.begin(),
        event.level.end(),
        event.level.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        }
    );
    
    // Trim leading and trailing whitespace
    auto trim = [](std::string& value) {
        const auto start = value.find_first_not_of(" \t\r\n");

        if (start == std::string::npos) {
            value.clear();
            return;
        }

        const auto end = value.find_last_not_of(" \t\r\n");
        value = value.substr(start, end - start + 1);
    };

    trim(event.source);
    trim(event.service);
    trim(event.message);
}

}