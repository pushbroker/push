package push.messages.hub

import push.messages.Cryptogram
import push.types.PublicKey
import push.types.Track

class HubClientCreateSessionLinkRequest(
    track: Track,
    val ephemeralKey: PublicKey,
    val cryptogram: Cryptogram,
) : HubClientMessage(track)