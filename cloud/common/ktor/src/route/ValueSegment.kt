package push.ktor.route

open class ValueSegment<T>(
    parent: Segment,
    value: T,
) : Segment(parent, value.toString())