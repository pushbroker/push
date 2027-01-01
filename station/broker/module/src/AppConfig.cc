export module push.broker:AppConfig;
import :settings.AppConfig;

namespace push::broker {
export class AppConfig : public settings::AppConfig {
  public:
    class Storage {
        std::filesystem::path _sessionPath;
        std::filesystem::path _systemPath;

      public:
        Storage(
            std::filesystem::path sessionPath,
            std::filesystem::path systemPath
        ) :
            _sessionPath(std::move(sessionPath)),
            _systemPath(std::move(systemPath)) {
        }

        [[nodiscard]]
        std::filesystem::path getSessionPath() const {
            return _sessionPath;
        }

        [[nodiscard]]
        std::filesystem::path getSystemPath() const {
            return _systemPath;
        }
    };

  private:
    Storage _storage;
    std::string _applicationVersion;

  public:
    AppConfig(
        settings::AppConfig appConfig,
        std::filesystem::path sessionStoragePath,
        std::filesystem::path systemStoragePath,
        std::string applicationVersion
    ) :
        settings::AppConfig(std::move(appConfig)),
        _storage(std::move(sessionStoragePath), std::move(systemStoragePath)),
        _applicationVersion(std::move(applicationVersion)) {
    }

    [[nodiscard]]
    Storage getStorage() const {
        return _storage;
    }

    [[nodiscard]]
    std::string getApplicationVersion() const {
        return _applicationVersion;
    }
};
}