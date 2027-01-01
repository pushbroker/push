export module push.broker:settings.AppConfigSerializer;
import :settings.AppConfig;

namespace push::broker::settings {
class AppConfigSerializer {
  public:
    AppConfigSerializer() = delete;

    static AppConfig decode(std::ifstream &stream);

  private:
    static std::chrono::seconds parseDuration(std::string_view value);
};
}