package push.application

import kotlinx.serialization.ExperimentalSerializationApi
import kotlinx.serialization.json.Json
import kotlinx.serialization.json.decodeFromStream
import kotlin.use

object Configuration {
    inline fun <reified R> load(): R =
        checkNotNull(
            Thread.currentThread().contextClassLoader
                ?.getResourceAsStream("config.json"),
        )
            .use(
                @OptIn(ExperimentalSerializationApi::class)
                Json::decodeFromStream,
            )
}