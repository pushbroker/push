export module push.broker:settings.session.SessionConfigSerializer;
import :settings.session.SessionConfig;

namespace push::broker::settings::session {
class SessionConfigSerializer {
  public:
    SessionConfigSerializer() = delete;

    static void encode(
        const SessionConfig &value,
        std::ofstream &stream
    );

    static SessionConfig decode(std::ifstream &stream);
};
}