export module push.messages:session.SessionClientMessage;

import std;

namespace push::messages::session {
export struct SessionClientMessage {
    virtual ~SessionClientMessage() = default;
};
}