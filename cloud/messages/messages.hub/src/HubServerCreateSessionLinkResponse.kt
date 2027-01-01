package push.messages.hub

import push.messages.Cryptogram
import push.types.Track

class HubServerCreateSessionLinkResponse(
    track: Track,
    val cryptogram: Cryptogram,
) : HubServerMessage(track)