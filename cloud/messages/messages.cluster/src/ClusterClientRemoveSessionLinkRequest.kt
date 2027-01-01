package push.messages.cluster

import push.types.SessionLinkId
import push.types.Track

class ClusterClientRemoveSessionLinkRequest(
    track: Track,
    val sessionLinkId: SessionLinkId,
) : ClusterClientMessage(track)