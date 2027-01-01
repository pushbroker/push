module;
#include <limits.h>
#include <sys/inotify.h>
#include <unistd.h>
export module push.broker:storage.Storage;
import :storage.SessionStorage;
import :storage.SubscriptionsStorage;
import :storage.ToastNotificationsStorage;
import :storage.UnitsStorage;

namespace push::broker::storage {
export class Storage {
    int _inotifyDescriptor;
    std::shared_ptr<UnitsStorage> _unitsStorage;
    std::shared_ptr<SubscriptionsStorage> _subscriptionsStorage;
    std::shared_ptr<ToastNotificationsStorage> _toastNotificationsStorage;
    SessionStorage _sessionStorage;
    Buffer _inotifyBuffer;
    std::optional<std::string> _apiToken;

  public:
    Storage(
        const std::shared_ptr<AppConfig> &appConfig,
        const Logger &logger
    ) :
        _inotifyDescriptor(initInotify()),
        _unitsStorage(std::make_shared<UnitsStorage>(_inotifyDescriptor, appConfig->getStorage(), logger)),
        _subscriptionsStorage(std::make_shared<SubscriptionsStorage>(_unitsStorage, appConfig)),
        _toastNotificationsStorage(std::make_shared<ToastNotificationsStorage>(_unitsStorage, _subscriptionsStorage)),
        _sessionStorage(appConfig, logger),
        _inotifyBuffer(sizeof(inotify_event) + NAME_MAX + 1),
        _apiToken(std::nullopt) {
    }

    Storage(const Storage &) = delete;

    Storage(Storage &&) noexcept = delete;

    Storage &operator=(const Storage &) = delete;

    Storage &operator=(Storage &&) noexcept = delete;

    virtual ~Storage() {
        close(_inotifyDescriptor);
    }

    [[nodiscard]]
    std::string getApiToken() const {
        return _apiToken.has_value() ? _apiToken.value() : throw AppException("Api token not initialized");
    }

    void setApiToken(const std::string_view value) {
        _apiToken = value;
    }

    [[nodiscard]]
    Uuid getSessionId() const {
        return _sessionStorage.getSessionId();
    }

    [[nodiscard]]
    X25519PrivateKey getPrivateKey() const {
        return _sessionStorage.getPrivateKey();
    }

    void resetSession(const Logger &logger) {
        _sessionStorage.reset(logger);
    }

    [[nodiscard]]
    std::shared_ptr<UnitsStorage> getUnitsStorage() const {
        return _unitsStorage;
    }

    [[nodiscard]]
    std::shared_ptr<SubscriptionsStorage> getSubscriptionsStorage() const {
        return _subscriptionsStorage;
    }

    [[nodiscard]]
    std::shared_ptr<ToastNotificationsStorage> getToastNotificationsStorage() const {
        return _toastNotificationsStorage;
    }

    [[nodiscard]]
    int getInotifyDescriptor() const {
        return _inotifyDescriptor;
    }

    [[nodiscard]]
    std::generator<UpdateVariant> getUpdates() {
        const ssize_t length(read(_inotifyDescriptor, _inotifyBuffer.data(), _inotifyBuffer.size()));
        if (length < 0)
            throw SystemException();
        if (length != 0) {
            const std::size_t size(Cast::Long::toULong(length));
            for (std::size_t pos(0); pos < size;) {
                const inotify_event *event(std::start_lifetime_as<inotify_event>(_inotifyBuffer.data(pos)));
                pos += sizeof(inotify_event) + event->len;
                if (event->len == 0)
                    continue;
                if (const std::optional<UpdateVariant> update(_unitsStorage->findUpdate(_inotifyDescriptor, event));
                    update.has_value()) {
                    co_yield update.value();
                }
            }
        }
    }

  private:
    static int initInotify() {
        const int descriptor(inotify_init1(IN_NONBLOCK));
        if (descriptor < 0)
            throw SystemException();
        return descriptor;
    }
};
}