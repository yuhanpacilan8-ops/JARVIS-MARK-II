#include "mod/MyMod.h"

#include <filesystem>
#include <algorithm>

#include <pl/Mod.hpp>

namespace clange_me {

ClangeMeMod &ClangeMeMod::instance() {
    static ClangeMeMod instance;
    return instance;
}

ClangeMeMod::ClangeMeMod()
    : mSelf(*ll::mod::NativeMod::current()) {}

bool ClangeMeMod::load() {
    auto &self = getSelf();

    self.getLogger().info("JARVIS MARK II initializing...");

    std::error_code ec;

    std::filesystem::create_directories(
        self.getDataDir(), ec
    );

    if (ec) {
        self.getLogger().error(
            "JARVIS data directory error: {}", ec.message()
        );
        return false;
    }

    std::filesystem::create_directories(
        self.getConfigDir(), ec
    );

    if (ec) {
        self.getLogger().error(
            "JARVIS config directory error: {}", ec.message()
        );
        return false;
    }

    mConfigFile.emplace();

    if (!mConfigFile->load()) {
        self.getLogger().warn(
            "JARVIS configuration could not load"
        );
        return false;
    }

    mConfig = mConfigFile->value();

    mConfig.hudOpacity = std::clamp(
        mConfig.hudOpacity, 0, 100
    );

    self.getLogger().info(
        "JARVIS MARK II loaded: {}",
        mConfig.assistantName
    );

    return true;
}

bool ClangeMeMod::enable() {
    auto &self = getSelf();

    if (!mConfig.enabled) {
        self.getLogger().info("JARVIS disabled in configuration");
        return true;
    }

    self.getLogger().info("JARVIS MARK II ONLINE");

    if (mConfig.offlineAssistant) {
        self.getLogger().info("Offline assistant enabled");
    }

    if (mConfig.hudEnabled) {
        self.getLogger().info("HUD enabled in configuration");
    }

    if (mConfig.mobRadar) {
        self.getLogger().info("Mob radar setting enabled");
    }

    self.getLogger().info(
        "Assistant: {}", mConfig.message
    );

    return true;
}

bool ClangeMeMod::disable() {
    getSelf().getLogger().info(
        "JARVIS MARK II shutting down..."
    );

    return true;
}

bool ClangeMeMod::unload() {
    getSelf().getLogger().info(
        "JARVIS MARK II unloading..."
    );

    mConfigFile.reset();

    return true;
}

} // namespace clange_me
