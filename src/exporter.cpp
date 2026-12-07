#include "edgetrace/exporter.hpp"

#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace edgetrace {

void Exporter::exportEvents (const std::vector<edgetrace::Event>& events, const std::string& filepath) {

    std::ofstream outFile(filepath);
    if (outFile.is_open()) {
        for (const auto& event : events) {
            json j = {
                {"timestamp", event.timestamp},
                {"source", event.source},
                {"level", event.level},
                {"service", event.service},
                {"message", event.message},
                {"metadata", event.metadata}
            };
            outFile << j.dump() << std::endl;
        }
        outFile.close();
    }
    else {
        std::cerr << "Error opening file for writing. \n";
    }

}

}