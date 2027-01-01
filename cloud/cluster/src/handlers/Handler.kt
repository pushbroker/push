package push.cluster.handlers

import org.slf4j.Logger

internal interface Handler<TInput> {
    context(logger: Logger)
    suspend fun handle(input: TInput)
}