#include "edgetrace/event.hpp"
#include "edgetrace/exporter.hpp"
#include "edgetrace/normalizer.hpp"
#include "edgetrace/parser.hpp"
#include "edgetrace/config.hpp"
#include "edgetrace/filter.hpp"
#include "edgetrace/redactor.hpp"

#include <iostream>

int main() {

    edgetrace::Parser parser;
    const std::string jsonInFile = "examples/sample_events.jsonl";
    std::vector<edgetrace::Event> eventsVector = parser.parse(jsonInFile);

    // for (const auto& event : eventsVector) {
    //     std::cout << event.timestamp << std::endl;
    // }

    edgetrace::ConfigLoader configloader;
    const std::string jsonConfigFile = "configs/edgetrace.json";
    edgetrace::Config configs =  configloader.load(jsonConfigFile);

    edgetrace::Filter filter(configs.filters);
    edgetrace::Normalizer normalizer;
    edgetrace::Redactor redactor;

    // Filter events
    std::vector<edgetrace::Event> filteredEvents;
    
    for (auto& event : eventsVector) {
        
        normalizer.normalize(event);
        
        redactor.redact(event);
        
        if (filter.shouldExport(event)) {
            filteredEvents.push_back(event);
        }
    }


    edgetrace::Exporter exporter;
    std::string jsonOutFile = "examples/normalized_events.jsonl";
    exporter.exportEvents(filteredEvents, jsonOutFile);

    std::cout << "Edgetrace\n";
    return 0; 
}