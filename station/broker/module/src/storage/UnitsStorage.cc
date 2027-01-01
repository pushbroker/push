module;
#include <sys/inotify.h>
export module push.broker:storage.UnitsStorage;
import :AppConfig;
import :AppException;
import :Constants;
import :settings.units.UnitConfigSerializer;
import :storage.updates.UpdateVariant;
import :system.SystemException;

import cppism.logging;

namespace push {
using cppism::logging::Logger;

namespace broker {
using settings::units::UnitConfig;
using settings::units::UnitConfigSerializer;
using storage::updates::ApplicationAddedUpdate;
using storage::updates::ApplicationRemovedUpdate;
using storage::updates::UpdateVariant;
using system::SystemException;

namespace storage {
class UnitsStorage {
    struct Application {
        const std::filesystem::path filename;

        explicit Application(const std::filesystem::path &path) :
            filename(path.filename()) {
        }

        [[nodiscard]]
        std::string getName() const {
            return filename.stem().string();
        }
    };

    struct Project {
        const int inotifyDescriptor;
        const std::string name;
        const int watchDescriptor;
        std::list<Application> applications;

        Project(
            const int inotifyDescriptor,
            const std::filesystem::path &path
        ) :
            inotifyDescriptor(inotifyDescriptor),
            name(std::move(path.filename())),
            watchDescriptor(initWatchDescriptor(inotifyDescriptor, path)),
            applications() {
            for (const std::filesystem::directory_entry &applicationFile : std::filesystem::directory_iterator(path)) {
                const std::filesystem::path &applicationFilePath(applicationFile.path());
                if (std::filesystem::is_regular_file(applicationFilePath) &&
                    applicationFilePath.filename().extension() == Constants::Paths::unitFileExtension)
                    applications.emplace_back(applicationFile.path());
            }
        }

        Project(Project &other) = delete;

        Project(Project &&other) = delete;

        Project &operator=(Project &other) = delete;

        Project &operator=(Project &&other) = delete;

        ~Project() {
            inotify_rm_watch(inotifyDescriptor, watchDescriptor);
        }
    };

    const std::filesystem::path _path;
    const int _watchDescriptor;
    std::list<Project> _projects;
    const Logger _logger;

  public:
    UnitsStorage(
        const int inotifyDescriptor,
        const AppConfig::Storage &storageConfig,
        Logger logger
    ) :
        _path(storageConfig.getSystemPath().append(Constants::Paths::unitsDirectoryName)),
        _watchDescriptor(initWatchDescriptor(inotifyDescriptor, _path)),
        _projects{},
        _logger(std::move(logger)) {
        for (const std::filesystem::directory_entry &projectDirectory : std::filesystem::directory_iterator(_path)) {
            if (std::filesystem::is_directory(projectDirectory))
                _projects.emplace_back(inotifyDescriptor, projectDirectory.path());
        }
    }

    [[nodiscard]]
    bool contains(
        const std::string &project,
        const std::string &application
    ) const {
        const auto projectIterator(findProject(project));
        if (projectIterator == _projects.end())
            return false;
        const auto applicationIterator(findApplication(projectIterator, application));
        return applicationIterator != projectIterator->applications.end();
    }

    [[nodiscard]]
    UnitConfig getUnit(
        const std::string &project,
        const std::string &application
    ) const {
        const auto projectIterator(findProject(project));
        if (projectIterator == _projects.end())
            throw AppException("Project '" + project + "' does not exist");

        const auto applicationIterator(findApplication(projectIterator, application));
        if (applicationIterator == projectIterator->applications.end())
            throw AppException("Application '" + project + ":" + application + "' does not exist");

        const std::filesystem::path path(
            std::filesystem::path(_path).append(projectIterator->name).append(applicationIterator->filename.string())
        );
        std::ifstream stream(path, std::ios::binary);
        if (!stream.is_open())
            throw AppException("Unit config file '" + path.string() + "' does not exist");
        return UnitConfigSerializer::decode(stream);
    }

    [[nodiscard]]
    std::map<std::string, std::list<std::string>> getApplications() const {
        std::map<std::string, std::list<std::string>> applications;
        std::ranges::transform(
            _projects,
            std::inserter(applications, applications.begin()),
            [](const Project &project) -> std::pair<std::string, std::list<std::string>> {
                std::list<std::string> keys;
                std::ranges::transform(
                    project.applications, std::back_inserter(keys), [](const Application &item) -> std::string {
                        return item.getName();
                    }
                );
                return std::make_pair(project.name, keys);
            }
        );
        return applications;
    }

    [[nodiscard]]
    std::optional<UpdateVariant> findUpdate(
        const int inotifyDescriptor,
        const inotify_event *event
    ) {
        std::optional<UpdateVariant> update(std::nullopt);
        if (event->wd == _watchDescriptor) {
            findProjectDirectoryUpdate(inotifyDescriptor, event);
        } else {
            update = findUnitFileUpdate(event);
        }
        return update;
    }

  private:
    [[nodiscard]]
    std::list<Project>::const_iterator findProject(const std::string &name) const {
        return std::ranges::find_if(_projects, [&name](const Project &item) -> bool {
            return item.name == name;
        });
    }

    [[nodiscard]]
    static std::list<Application>::const_iterator findApplication(
        const std::list<Project>::const_iterator &projectIterator,
        const std::string &name
    ) {
        return std::ranges::find_if(projectIterator->applications, [&name](const Application &item) -> bool {
            return item.getName() == name;
        });
    }

    [[nodiscard]]
    static std::list<Application>::const_iterator findApplication(
        const std::list<Project>::const_iterator &projectIterator,
        const std::filesystem::path &filename
    ) {
        return std::ranges::find_if(projectIterator->applications, [&filename](const Application &item) -> bool {
            return item.filename == filename;
        });
    }

    void findProjectDirectoryUpdate(
        const int inotifyDescriptor,
        const inotify_event *event
    ) {
        if ((event->mask & IN_ISDIR) != IN_ISDIR)
            return;
        if ((event->mask & (IN_CREATE | IN_MOVED_TO)) != 0) {
            const std::filesystem::path path(std::filesystem::path(_path).append(event->name));
            const auto &project(_projects.emplace_back(inotifyDescriptor, path));
            _logger.info("Project directory '{}' added", project.name);
        } else if ((event->mask & (IN_DELETE | IN_MOVED_FROM)) != 0) {
            const auto project(findProject(event->name));
            _logger.info("Project directory '{}' removed", project->name);
            _projects.erase(project);
        }
    }

    std::optional<UpdateVariant> findUnitFileUpdate(const inotify_event *event) {
        std::optional<UpdateVariant> update(std::nullopt);
        if ((event->mask & IN_ISDIR) == IN_ISDIR)
            return update;

        const auto projectIterator(std::ranges::find_if(_projects, [event](const Project &item) -> bool {
            return item.watchDescriptor == event->wd;
        }));
        if (projectIterator == _projects.end())
            return update;
        const std::filesystem::path path(
            std::filesystem::path(_path).append(projectIterator->name).append(event->name)
        );
        const std::filesystem::path filename(path.filename());
        if (filename.extension() != Constants::Paths::unitFileExtension)
            return update;
        if ((event->mask & (IN_CREATE | IN_MOVED_TO)) != 0) {
            const auto application(projectIterator->applications.emplace_back(path));
            update = std::make_optional<ApplicationAddedUpdate>(projectIterator->name, application.getName());
            _logger.info("Application file '{}:{}' added", projectIterator->name, application.getName());
        } else if ((event->mask & (IN_DELETE | IN_MOVED_FROM)) != 0) {
            const auto applicationIterator(findApplication(projectIterator, filename));
            if (applicationIterator != projectIterator->applications.end()) {
                update =
                    std::make_optional<ApplicationRemovedUpdate>(projectIterator->name, applicationIterator->getName());
                _logger.info("Application file '{}:{}' removed", projectIterator->name, applicationIterator->getName());
                projectIterator->applications.erase(applicationIterator);
            }
        }
        return update;
    }

    static int initWatchDescriptor(
        const int inotifyDescriptor,
        const std::filesystem::path &path
    ) {
        const int descriptor(inotify_add_watch(inotifyDescriptor, path.c_str(), IN_CREATE | IN_DELETE | IN_MOVE));
        if (descriptor < 0)
            throw SystemException();
        return descriptor;
    }
};
}
}
}