export module push.broker:StartupArgs;
import :Constants;

import cppism.logging;

namespace push {
using cppism::logging::Logger;

namespace broker {
export struct StartupArgs {
    static constexpr std::string_view SESSION_STORAGE_ARG_KEY = "--session-storage";
    static constexpr std::string_view SYSTEM_STORAGE_ARG_KEY = "--system-storage";
    static constexpr std::string_view VERSION_ARG_KEY = "--version";

    std::filesystem::path sessionStoragePath;
    std::filesystem::path systemStoragePath;
    bool hasVersionArg;

    StartupArgs(
        const std::span<char *> args,
        const std::string_view &applicationName,
        const Logger &logger
    ) :
        sessionStoragePath(std::filesystem::path(Constants::Paths::sessionConfigDirectory).append(applicationName)),
        systemStoragePath(std::filesystem::path(Constants::Paths::systemConfigDirectory).append(applicationName)),
        hasVersionArg(false) {
        for (const char *arg : args.subspan(1)) {
            if (std::string_view(arg).starts_with(SESSION_STORAGE_ARG_KEY)) {
                sessionStoragePath = std::string(arg).substr(SESSION_STORAGE_ARG_KEY.size());
            } else if (std::string_view(arg).starts_with(SYSTEM_STORAGE_ARG_KEY)) {
                systemStoragePath = std::string(arg).substr(SYSTEM_STORAGE_ARG_KEY.size());
            } else if (std::strcmp(arg, VERSION_ARG_KEY.begin()) == 0) {
                hasVersionArg = true;
            }
        }
        logger.debug("Session storage path: {}", sessionStoragePath);
        logger.debug("System storage path: {}", systemStoragePath);
    }
};
}
}