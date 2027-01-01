package push.messages.hub

import push.messages.Cryptogram
import push.types.Track

class HubClientSessionLinkMessage(
    track: Track,
    val cryptogram: Cryptogram,
) : HubClientMessage(track)