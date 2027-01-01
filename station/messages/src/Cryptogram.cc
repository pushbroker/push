export module push.messages:Cryptogram;

import std;
import push.common;

namespace push::messages {
export struct Cryptogram {
    Buffer payload;
    Buffer iv;

    Cryptogram(
        Buffer payload,
        Buffer iv
    ) :
        payload(std::move(payload)),
        iv(std::move(iv)) {
    }

    bool operator==(const Cryptogram &other) const = default;
};
}