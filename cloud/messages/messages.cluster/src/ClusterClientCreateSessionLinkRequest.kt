package push.messages.cluster

import push.messages.Cryptogram
import push.types.PublicKey
import push.types.Track
import kotlin.uuid.Uuid

class ClusterClientCreateSessionLinkRequest(
    track: Track,
    val requestId: Uuid,
    val ephemeralKey: PublicKey,
    val cryptogram: Cryptogram,
) : ClusterClientMessage(track)