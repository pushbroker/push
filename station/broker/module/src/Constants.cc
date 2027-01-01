export module push.broker:Constants;

import std;

namespace push::broker {
export struct Constants {
    struct Paths {
        Paths() = delete;
        static constexpr std::string_view sessionConfigDirectory = ".config";
        static constexpr std::string_view systemConfigDirectory = "etc";
        static constexpr std::string_view configFileName = "config.txtpb";
        static constexpr std::string_view privateKeyFilename = "key.der";
        static constexpr std::string_view unitsDirectoryName = "units";
        static constexpr std::string_view unitFileExtension = ".txtpb";
    };

    Constants() = delete;
    static constexpr auto mainLoopDelay = std::chrono::milliseconds(333);
};
}