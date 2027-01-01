package push.gateway

enum class AuthenticationName(val value: String) {
    JWT("JWT"),
    ClusterToken("ClusterToken"),
    SessionToken("SessionToken"),
}