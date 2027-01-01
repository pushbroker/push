#include <csignal>
#include <cstdlib>
#include <cstring>
#include <curl/curl.h>

import Metadata;

import std;
import cppism.logging;
import cppism.stc;
import push.broker;
import push.contract;
import push.dbus;

using cppism::logging::Logger;
using cppism::logging::formats::Text;
using cppism::logging::sinks::Terminal;
using cppism::stc::Scope;
using push::broker::AppConfig;
using push::broker::AppException;
using push::broker::Constants;
using push::broker::StartupArgs;
using push::broker::dbus::DBusHandlers;
using push::broker::dbus::DBusUnitEngine;
using push::broker::dispatching::storage::StorageEvents;
using push::broker::dispatching::websocket::MessagesService;
using push::broker::net::HttpConnectionException;
using push::broker::storage::Files;
using push::broker::storage::Storage;
using push::broker::system::PollUnitEngine;
using push::broker::system::TickUnitEngine;
using push::broker::upstream::PeerClient;
using push::broker::upstream::PeerUnitEngine;
using push::contract::dbus::broker::BrokerService;
using push::dbus::DBusClient;
using push::dbus::messages::DBusSignalMessage;
using push::dbus::messages::arguments::DBusStringArgument;

static bool initSignalHandlers();
static std::shared_ptr<Storage> initStorage(
    const std::shared_ptr<AppConfig> &appConfig,
    const Logger &logger
);
static std::shared_ptr<DBusClient> initDBusClient(
    const std::shared_ptr<Storage> &storage,
    const std::shared_ptr<AppConfig> &appConfig,
    const Logger &logger
);

namespace {
const Logger logger(Logger::of<Terminal, Text>());
const std::unique_ptr<Scope> scope(std::make_unique<Scope>());
}

int main(
    const int argc,
    char *argv[]
) {
    const StartupArgs startupArgs(std::span<char *>(argv, argc), Metadata::Application::name, logger);
    if (startupArgs.hasVersionArg) {
        std::cout << Metadata::Application::version << std::endl;
        return EXIT_SUCCESS;
    }

    if (!initSignalHandlers()) {
        logger.error("Failed to initialize signal handlers");
        return EXIT_FAILURE;
    }
    if (curl_global_init(CURL_GLOBAL_ALL) != CURLE_OK) {
        logger.error("Failed to initialize curl");
        return EXIT_FAILURE;
    }

    const std::shared_ptr<AppConfig> appConfig(
        Files::readAppConfig(
            startupArgs.sessionStoragePath,
            startupArgs.systemStoragePath,
            std::string(Metadata::Application::version),
            logger
        )
    );
    const std::shared_ptr<Storage> storage(initStorage(appConfig, logger));
    const std::shared_ptr<DBusClient> dbusClient(initDBusClient(storage, appConfig, logger));
    const std::shared_ptr<PeerClient> peerClient(std::make_shared<PeerClient>(storage, appConfig));
    const std::shared_ptr<MessagesService> messagesService(
        std::make_shared<MessagesService>(peerClient, dbusClient, storage, appConfig, logger)
    );
    const std::shared_ptr<StorageEvents> storageEvents(std::make_shared<StorageEvents>(peerClient, storage));

    scope->emplace<PeerUnitEngine>(peerClient, storage, appConfig, logger);
    scope->emplace<PollUnitEngine>(Constants::mainLoopDelay);
    scope->emplace<DBusUnitEngine>(dbusClient);
    scope->emplace<TickUnitEngine>();
    scope->launch(&MessagesService::dispatch, messagesService);
    scope->launch(&StorageEvents::dispatch, storageEvents);
    scope->wait();

    curl_global_cleanup();
    return EXIT_SUCCESS;
}

static bool setSignalHandler(
    const int signal,
    void (*handler)(int)
) {
    return std::signal(signal, handler) != SIG_ERR;
}

static void onSignal(int signal) {
    setSignalHandler(signal, SIG_DFL);
    const char *name = sigdescr_np(signal);
    const std::string message(std::format("{} ({}) signal received", name, signal));
    switch (signal) {
        case SIGINT:
        case SIGTERM:
            logger.info(message);
            scope->close();
            return;
        case SIGSEGV:
            logger.error("{}", std::stacktrace::current());
            break;
        default:
            logger.warn(message);
            break;
    }
    if (std::raise(signal) != 0)
        throw AppException("Signal reraising failed");
}

static bool initSignalHandlers() {
    const auto signals = {
        SIGINT,
        SIGTERM,
        SIGSEGV,
    };
    return std::ranges::all_of(signals, [](const auto signal) -> bool {
        return setSignalHandler(signal, onSignal);
    });
}

static std::shared_ptr<Storage> initStorage(
    const std::shared_ptr<AppConfig> &appConfig,
    const Logger &logger
) {
    while (true) {
        try {
            return std::make_shared<Storage>(appConfig, logger);
        } catch (const HttpConnectionException &e) {
            logger.warn(e.what());
            std::this_thread::sleep_for(appConfig->getRetryTimeout());
        }
    }
}

static std::shared_ptr<DBusClient> initDBusClient(
    const std::shared_ptr<Storage> &storage,
    const std::shared_ptr<AppConfig> &appConfig,
    const Logger &logger
) {
    const BrokerService brokerService(
        appConfig->getDBusServiceNameSuffix().has_value() ? BrokerService(appConfig->getDBusServiceNameSuffix().value())
                                                          : BrokerService()
    );
    std::shared_ptr<DBusClient> dbusClient(std::make_shared<DBusClient>(brokerService.busName, logger));
    DBusHandlers::init(dbusClient, storage, brokerService, logger);
    dbusClient->send(DBusSignalMessage(
        brokerService.getOnlineSignal(),
        {
            DBusStringArgument(std::format("{}", storage->getSessionId())),
        }
    ));
    return dbusClient;
}