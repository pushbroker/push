package push.cluster.handlers

import org.slf4j.Logger

internal interface ContextHandler<TInput, TArg> {
    context(logger: Logger)
    suspend fun handle(input: TInput, arg: TArg)
}