package push.messages.cluster

import push.messages.Cryptogram
import push.types.SessionLinkId
import push.types.Track
import kotlin.uuid.Uuid

class ClusterServerCreateSessionLinkResponse(
    track: Track,
    val requestId: Uuid,
    val result: Result,
) : ClusterServerMessage(track) {
    sealed interface Result

    class Success(
        val sessionLinkId: SessionLinkId,
        val cryptogram: Cryptogram,
    ) : Result

    class Error(
        val cryptogram: Cryptogram,
    ) : Result
}