#include "edgetrace/redactor.hpp"

#include <regex>
#include <cctype>
#include <algorithm>

namespace edgetrace {

void Redactor::redactMetadata(const std::unordered_set<std::string>& sensitiveKeys, nlohmann::json& data) {
    if(data.is_object()) {
        nlohmann::json normalized = nlohmann::json::object();

        for (auto it = data.begin(); it != data.end(); ++it) {
            std::string key = it.key();

            std::transform(
                key.begin(),
                key.end(),
                key.begin(),
                [](unsigned char c) {
                    return static_cast<char>(std::toupper(c));
                }
            );
            
            nlohmann::json value = it.value();
                
            if (sensitiveKeys.contains(key)) {
                value = "[REDACTED]";
            }
            else {
                redactMetadata(sensitiveKeys, value);
            }
            
            // Detect collisions caused by uppercase conversion.
            if (normalized.contains(key)) {
                normalized[key] = "[REDACTED]";
            }
            else {
                normalized[key] = std::move(value);
            }
        }
        data = std::move(normalized);
    }
    else if (data.is_array()) {
        for (auto& it : data) {
            redactMetadata(sensitiveKeys, it);
        }
    }
}

void Redactor::redactMessage(std::string& message) {
    
    // Sensitive key followed by = or :
    static const std::regex keyValueRegex(
        R"((^|[^A-Za-z0-9_])((?:[A-Za-z0-9_]+_)?(?:API[_-]?KEY|API[_-]?SECRET|SECRET[_-]?KEY|CLIENT[_-]?SECRET|PASSWORD|PASSWD|PWD|ACCESS[_-]?TOKEN|REFRESH[_-]?TOKEN|AUTH[_-]?TOKEN|PRIVATE[_-]?KEY|AWS_SECRET_ACCESS_KEY)\s*[:=]\s*)(?:"[^"]*"|'[^']*'|[^\s,;]+))",
        std::regex_constants::icase
    );

    // Authorization: Bearer <token>
    static const std::regex bearerRegex(
        R"((Authorization\s*:\s*Bearer\s+)[A-Za-z0-9._~+/-]+=*)",
        std::regex_constants::icase
    );

    message = std::regex_replace(
        message, keyValueRegex, "$1$2[REDACTED]"
    );

    message = std::regex_replace(
        message, bearerRegex, "$1[REDACTED]"
    );
}

void Redactor::redact(Event& event) {
    const std::unordered_set<std::string> sensitiveKeys = {
        // API keys and secrets
        "API_KEY", "API-KEY", "APIKEY", "_API_KEY",
        "API_SECRET", "API-SECRET", "APISECRET",
        "SECRET_KEY", "SECRET-KEY", "SECRETKEY",
        "CLIENT_SECRET", "CLIENT-SECRET",

        // Passwords
        "PASSWORD", "PASSWD", "PASS", "PWD",
        "USER_PASSWORD", "DB_PASSWORD",

        // Authentication and authorization
        "AUTH", "AUTHORIZATION", "AUTH_TOKEN",
        "BEARER_TOKEN", "BASIC_AUTH",
        "CREDENTIALS", "CREDENTIAL",
        "AUTHENTICATION",

        // Tokens
        "ACCESS_TOKEN", "REFRESH_TOKEN", "ID_TOKEN",
        "JWT", "JWT_TOKEN", "SESSION_TOKEN",
        "SESSION_ID", "CSRF_TOKEN", "TOKEN",

        // Cloud credentials
        "AWS_ACCESS_KEY_ID", "AWS_SECRET_ACCESS_KEY",
        "AWS_SESSION_TOKEN",
        "AZURE_CLIENT_SECRET",
        "AZURE_STORAGE_KEY",
        "GCP_SERVICE_ACCOUNT_KEY",

        // Database credentials
        "DATABASE_URL", "DB_URL",
        "CONNECTION_STRING", "CONNECTION_URI",

        // Private keys and certificates
        "PRIVATE_KEY", "SSH_PRIVATE_KEY",
        "CLIENT_CERTIFICATE",
        "TLS_PRIVATE_KEY"
    };

    redactMetadata(sensitiveKeys, event.metadata);
    redactMessage(event.message);
}

}