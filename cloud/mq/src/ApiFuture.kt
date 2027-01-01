package push.mq

import com.google.api.core.ApiFuture
import com.google.api.core.ApiFutureCallback
import com.google.api.core.ApiFutures
import com.google.common.util.concurrent.MoreExecutors
import kotlinx.coroutines.CancellableContinuation
import kotlinx.coroutines.suspendCancellableCoroutine
import kotlin.coroutines.resume
import kotlin.coroutines.resumeWithException

private class Callback<T>(
    private val continuation: CancellableContinuation<T>,
) : ApiFutureCallback<T> {
    override fun onFailure(t: Throwable) {
        continuation.resumeWithException(t)
    }

    override fun onSuccess(result: T) {
        continuation.resume(result)
    }
}

suspend fun <T> ApiFuture<T>.await(): T =
    suspendCancellableCoroutine { continuation: CancellableContinuation<T> ->
        ApiFutures.addCallback(
            this,
            Callback<T>(continuation),
            MoreExecutors.directExecutor(),
        )

        continuation.invokeOnCancellation {
            cancel(false)
        }
    }
