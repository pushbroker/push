package push.ktor.route

abstract class NestedSegment(
    parent: Segment,
    name: String,
) : Segment(parent, name)