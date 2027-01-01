package push.gateway.api.routing

object ApiPath {
    val applications: ApplicationsSegment
        get() = ApplicationsSegment()

    val clusters: ClustersSegment
        get() = ClustersSegment()

    val notifications: NotificationsSegment
        get() = NotificationsSegment()

    val sessions: SessionsSegment
        get() = SessionsSegment()
}