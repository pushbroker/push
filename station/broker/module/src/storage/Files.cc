export module push.broker:storage.Files;
import :AppConfig;
import :AppException;
import :Constants;
import :crypto.x25519.X25519PrivateKey;
import :settings.AppConfigSerializer;
import :settings.session.SessionConfigSerializer;

import cppism.logging;

namespace push {
using cppism::logging::Logger;

namespace broker {
using crypto::x25519::X25519PrivateKey;
using settings::AppConfigSerializer;
using settings::session::SessionConfig;
using settings::session::SessionConfigSerializer;

namespace storage {
export class Files {
  public:
    Files() = delete;

    static std::shared_ptr<AppConfig> readAppConfig(
        const std::filesystem::path &sessionStoragePath,
        const std::filesystem::path &systemStoragePath,
        const std::string &applicationVersion,
        const Logger &logger
    ) {
        const std::filesystem::path configFilePath(
            std::filesystem::path(systemStoragePath).append(Constants::Paths::configFileName)
        );
        if (std::ifstream stream(configFilePath, std::ios::binary); stream.is_open()) {
            const settings::AppConfig baseAppConfig(AppConfigSerializer::decode(stream));
            std::shared_ptr<AppConfig> appConfig(
                std::make_shared<AppConfig>(baseAppConfig, sessionStoragePath, systemStoragePath, applicationVersion)
            );
            if (const std::filesystem::path sessionPath(appConfig->getStorage().getSessionPath());
                std::filesystem::create_directories(sessionPath))
                logger.info("Session storage directory created: {}", sessionPath);
            return appConfig;
        }
        throw AppException("Configuration file not found at {}", configFilePath);
    }

    static SessionConfig readSessionConfig(const AppConfig::Storage &storage) {
        std::ifstream stream(storage.getSessionPath().append(Constants::Paths::configFileName), std::ios::binary);
        return stream.is_open() ? SessionConfigSerializer::decode(stream) : SessionConfig();
    }

    static void writeSessionConfig(
        const SessionConfig &sessionConfig,
        const AppConfig::Storage &storage
    ) {
        std::ofstream stream(storage.getSessionPath().append(Constants::Paths::configFileName));
        SessionConfigSerializer::encode(sessionConfig, stream);
    }

    static X25519PrivateKey readPrivateKey(const AppConfig::Storage &storage) {
        return X25519PrivateKey::readFromFile(storage.getSessionPath().append(Constants::Paths::privateKeyFilename));
    }

    static void writePrivateKey(
        const X25519PrivateKey &key,
        const AppConfig::Storage &storage
    ) {
        key.writeToFile(storage.getSessionPath().append(Constants::Paths::privateKeyFilename));
    }
};
}
}
}