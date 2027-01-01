export module push.broker:storage.SubscriptionsStorage;
import :settings.session.Subscription;
import :storage.UnitsStorage;

namespace push::broker {
using settings::session::Subscription;

namespace storage {
class SubscriptionsStorage {
    using SubscriptionsCollection = std::map<std::string, std::string>;
    using ApplicationsCollection = std::map<std::string, SubscriptionsCollection>;
    using ProjectsCollection = std::map<std::string, ApplicationsCollection>;

    std::shared_ptr<UnitsStorage> _unitsStorage;
    std::shared_ptr<AppConfig> _appConfig;
    ProjectsCollection _projects;

  public:
    SubscriptionsStorage(
        std::shared_ptr<UnitsStorage> unitsStorage,
        std::shared_ptr<AppConfig> appConfig
    ) :
        _unitsStorage(std::move(unitsStorage)),
        _appConfig(std::move(appConfig)),
        _projects() {
    }

    [[nodiscard]]
    std::list<Subscription> findSubscriptions(
        const std::string &project,
        const std::string &application,
        const std::optional<std::string> &instance
    ) const {
        std::list<Subscription> result;
        const auto projectIterator(_projects.find(project));
        if (projectIterator == _projects.end())
            return result;
        const auto applicationIterator(projectIterator->second.find(application));
        if (applicationIterator == projectIterator->second.end())
            return result;
        if (instance.has_value()) {
            if (const auto subscriptionIterator(applicationIterator->second.find(instance.value()));
                subscriptionIterator != applicationIterator->second.end()) {
                result.emplace_back(subscriptionIterator->first, subscriptionIterator->second);
            }
        } else {
            for (const auto &[instance, busName] : applicationIterator->second)
                result.emplace_back(instance, busName);
        }
        return result;
    }

    std::string addSubscription(
        const std::string &project,
        const std::string &application,
        const std::string &busName
    ) {
        std::optional<std::map<std::string, SubscriptionsCollection>::iterator> applicationIterator(std::nullopt);
        if (auto projectIterator(_projects.find(project)); projectIterator == _projects.end()) {
            if (_unitsStorage->contains(project, application)) {
                projectIterator = _projects.emplace(project, std::map<std::string, SubscriptionsCollection>()).first;
                applicationIterator = projectIterator->second.emplace(application, SubscriptionsCollection()).first;
            }
        } else {
            std::map<std::string, std::map<std::string, std::string>> &applications(projectIterator->second);
            applicationIterator = applications.find(application);
            if (applicationIterator == applications.end() && _unitsStorage->contains(project, application))
                applicationIterator = applications.emplace(project, SubscriptionsCollection()).first;
        }
        if (applicationIterator.has_value()) {
            std::map<std::string, std::string> &instances(applicationIterator.value()->second);
            const auto existingInstance(std::ranges::find_if(instances, [&busName](const auto &instanceItem) -> bool {
                return instanceItem.second == busName;
            }));
            std::string instance;
            if (existingInstance == instances.end()) {
                do {
                    instance = generateInstanceName(_appConfig->getInstanceNameLength());
                } while (!instances.emplace(instance, busName).second);
            } else {
                instance = existingInstance->first;
            }
            return instance;
        }
        throw AppException("Application not found");
    }

    [[nodiscard]]
    std::optional<Subscription> removeSubscription(const std::string &busName) {
        for (auto &[project, applications] : _projects) {
            for (auto &[application, instances] : applications) {
                for (const auto &[instance, instanceBusName] : instances) {
                    if (instanceBusName == busName) {
                        std::optional<Subscription> subscription(
                            std::make_optional<Subscription>(instance, instanceBusName)
                        );
                        instances.erase(instance);
                        if (instances.empty()) {
                            applications.erase(application);
                            if (applications.empty()) {
                                _projects.erase(project);
                            }
                        }
                        return subscription;
                    }
                }
            }
        }
        return std::optional<Subscription>(std::nullopt);
    }

  private:
    [[nodiscard]]
    static std::string generateInstanceName(const std::uint8_t length) {
        std::random_device randomDevice;
        std::mt19937 engine(randomDevice());
        std::uniform_int_distribution distribution('a', 'z');

        std::string result;
        result.resize(length);
        for (std::size_t i(0); i < length; i++)
            result.at(i) = distribution(engine);
        return result;
    }
};
}
}