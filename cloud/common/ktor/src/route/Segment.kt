package push.ktor.route

abstract class Segment(
    private val parent: Segment?,
    val name: String,
) {
    val path: String
        get() = buildString(::append)

    private fun append(
        builder: StringBuilder,
    ) {
        parent?.append(builder)
        builder.append('/')
        builder.append(name)
    }
}