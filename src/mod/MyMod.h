#pragma once

#include <string>
#include <string_view>

#include <pl/Config.hpp>

namespace clange_me {

struct ModConfig {
    int version = 1;
    bool enabled = true;

    bool hudEnabled = true;
    bool offlineAssistant = true;
    bool mobRadar = true;
    bool threatAlerts = true;
    bool healthDisplay = true;

    int hudOpacity = 85;

    std::string assistantName = "JARVIS MARK II";
    std::string message = "At your service.";
};

nlohmann::json makeDefaultConfigJson();
nlohmann::json makeConfigSchemaJson();

}

template <> struct pl::config::Schema<clange_me::ModConfig> {
    static constexpr std::string_view title = "JARVIS MARK II";
    static constexpr std::string_view description = "Offline AI companion HUD";

    static constexpr FieldSchema field(std::string_view name) {
        if (name == "version")
            return {.title = "Version", .readOnly = true};
        if (name == "enabled")
            return {.title = "Enabled"};
        if (name == "hudEnabled")
            return {.title = "JARVIS HUD"};
        if (name == "offlineAssistant")
            return {.title = "Offline Assistant"};
        if (name == "mobRadar")
            return {.title = "Mob Radar"};
        if (name == "threatAlerts")
            return {.title = "Threat Alerts"};
        if (name == "healthDisplay")
            return {.title = "Health Display"};
        if (name == "hudOpacity")
            return {.title = "HUD Opacity"};
        if (name == "assistantName")
            return {.title = "Assistant Name"};
        if (name == "message")
            return {.title = "Assistant Message"};
        return {};
    }
};

