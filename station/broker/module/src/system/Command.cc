module;
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
export module push.broker:system.Command;

import std;
import cppism.logging;

namespace push {
using cppism::logging::Logger;

namespace broker::system {
class Command {
    std::string _command;

  public:
    explicit Command(std::string command) :
        _command(std::move(command)) {
    }

    void launch(const Logger &logger) const {
        logger.debug("Launching command: {}", _command);
        std::vector<std::string> cmd{
            "systemd-run",
            "--user",
            "--collect",
            "--",
        };
        cmd.append_range(std::views::split(_command, ' ') | std::ranges::to<std::vector<std::string>>());

        std::vector<char *> argv;
        argv.reserve(cmd.size() + 1);
        for (std::string &token : cmd) {
            argv.push_back(token.data());
        }
        argv.push_back(nullptr);

        pid_t pid(0);
        if (posix_spawnp(&pid, argv.front(), nullptr, nullptr, argv.data(), environ) != 0) {
            logger.error("Can't start process");
            return;
        }
        int wstatus(0);
        waitpid(pid, &wstatus, 0);
        if (WIFEXITED(wstatus) && WEXITSTATUS(wstatus) == 0) {
            logger.info("Process launched");
        } else {
            logger.error("Process launcher failed");
        }
    }
};
}
}