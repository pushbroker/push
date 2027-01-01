export module push.broker:settings.AppConfig;

import std;

namespace push::broker::settings {
class AppConfig {
    std::string _serverUrl;
    std::optional<std::string> _dbusServiceNameSuffix;
    std::chrono::seconds _cacheTimeout;
    std::chrono::seconds _retryTimeout;
    std::uint8_t _instanceNameLength;

  public:
    AppConfig(
        std::string serverUrl,
        std::optional<std::string> dbusServiceNameSuffix,
        std::chrono::seconds cacheTimeout,
        std::chrono::seconds retryTimeout,
        const std::uint8_t instanceNameLength
    ) :
        _serverUrl(std::move(serverUrl)),
        _dbusServiceNameSuffix(std::move(dbusServiceNameSuffix)),
        _cacheTimeout(std::move(cacheTimeout)),
        _retryTimeout(std::move(retryTimeout)),
        _instanceNameLength(instanceNameLength) {
    }

    [[nodiscard]]
    std::string getServerUrl() const {
        return _serverUrl;
    }

    [[nodiscard]]
    std::optional<std::string> getDBusServiceNameSuffix() const {
        return _dbusServiceNameSuffix;
    }

    [[nodiscard]]
    std::chrono::seconds getCacheTimeout() const {
        return _cacheTimeout;
    }

    [[nodiscard]]
    std::chrono::seconds getRetryTimeout() const {
        return _retryTimeout;
    }

    [[nodiscard]]
    std::uint8_t getInstanceNameLength() const {
        return _instanceNameLength;
    }
};
}