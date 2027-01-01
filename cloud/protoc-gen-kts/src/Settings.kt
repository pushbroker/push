import org.jetbrains.amper.plugins.Configurable

@Configurable
interface Settings {
    val version: String
    val protoPath: String get() = "proto"
    val includes: List<String> get() = emptyList()
    val httpRequestTimeoutMs: Int get() = 300_000
    val protocTimeoutMs: Int get() = 30_000
}