
#include "edgetrace/parser.hpp"

#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <regex>

using json = nlohmann::json;

namespace edgetrace {

bool Parser::validateEventJson(const nlohmann::json& eventJson, std::string& error) {
    std::vector<std::string> requiredFields = {
        "level", "message", "service", "source", "timestamp"
    };

    // Required Fields check : Missing or NULL
    for (const auto& field : requiredFields) {
        if (!eventJson.contains(field) || eventJson[field].is_null()) {
            error = "Missing or null field " + field;
            return false;
        }
    }

    // Valide type check
    for (const auto& field : requiredFields) {
        if (!eventJson[field].is_string()) {
            error = "Field must be a string : " + field;
            return false;
        }
    }

    // Valid formatting check
    std::regex timestampRegex(R"(^\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z$)");
    std::string timestamp = eventJson["timestamp"].get<std::string>();

    if (!std::regex_match(timestamp, timestampRegex)) {
        error = "Invalid timestamp format";
        return false;
    }

    const std::string level = eventJson["level"];
    if (level != "INFO" && level != "DEBUG" &&
        level != "WARN" && level != "ERROR") {
        error = "Invalid log level";
        return false;
    }

    return true;
}

std::vector<edgetrace::Event> Parser::parse(const std::string& filepath) {   

    std::vector<edgetrace::Event> eventsVector;

    std::ifstream jsonInFile(filepath);   // running from project root so have to specify path according to that
    std::string line;

    uint16_t lineNumber = 0;
    if (jsonInFile.is_open()) {
        while (std::getline(jsonInFile, line)) {
            try {
                lineNumber++;
                // Handlling empty lines or whitespace-only lines
                if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
                    continue;
                }

                json eventJson = json::parse(line);
            
                std::string valdationError;
                
                // Handling empty fields, incorrect fields, missing fields, type check, field value check
                if (!validateEventJson(eventJson, valdationError)) {
                    std::cerr << "Line " << lineNumber << ": "
                                    << valdationError << '\n';
                    continue;
                }
                
                edgetrace::Event eventObject;   // Not using malloc here because its not a good option. this object will be destroyed after the function completion but we will push a copy of this into the vector which wont get destroyed because vectors can handle pass_by_value

                eventObject.timestamp = eventJson["timestamp"];
                eventObject.source = eventJson["source"];
                eventObject.level = eventJson["level"];
                eventObject.service = eventJson["service"];
                eventObject.message = eventJson["message"];
                if(eventJson.contains("metadata")) {
                    eventObject.metadata = eventJson["metadata"];
                    // std::cout << eventJson["metadata"]["model"].get<std::string>() << "\n";
                }
                eventsVector.push_back(eventObject);
            }
            catch (const json::parse_error& e) {
                std::cerr << "Malformed JSON at line " << lineNumber
                            << ": " << e.what() << '\n';
                continue;            
            }
        }
        jsonInFile.close();
    }
    else {
        std::cerr << "Error opening file for reading. \n";
    }
    return eventsVector;
}

}