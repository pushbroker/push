package push.messages.cluster

import push.messages.Cryptogram
import push.types.SessionLinkId
import push.types.Track

class ClusterServerSessionLinkMessage(
    track: Track,
    val sessionLinkId: SessionLinkId,
    val cryptogram: Cryptogram,
) : ClusterServerMessage(track)