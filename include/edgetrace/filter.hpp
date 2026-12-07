#pragma once

#include <string>
#include <vector>
#include "event.hpp"

namespace edgetrace {

struct FilterConfig{
    std::vector<std::string> levels;
    std::vector<std::string> sources;
    std::vector<std::string> services;   
};

class Filter {
private:
    FilterConfig config;

public:
    explicit Filter(const FilterConfig& config);

    bool shouldExport(const Event& event) const;
};

}