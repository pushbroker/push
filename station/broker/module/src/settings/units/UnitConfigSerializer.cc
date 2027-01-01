export module push.broker:settings.units.UnitConfigSerializer;
import :settings.units.UnitConfig;

namespace push::broker::settings::units {
class UnitConfigSerializer {
  public:
    UnitConfigSerializer() = delete;

    static UnitConfig decode(std::ifstream &stream);

  private:
    static std::optional<UnitConfig::Application> decodeApplication(const auto &value);

    static std::optional<UnitConfig::Application::Action> decodeAction(const auto &value);

    static UnitConfig::Application::Action::Arguments decodeArguments(const auto &value);
};
}