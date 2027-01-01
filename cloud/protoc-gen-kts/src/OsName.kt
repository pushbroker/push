internal enum class OsName(val value: String) {
    Linux("linux"),
    ;

    companion {
        fun current(): OsName {
            val osName: String =
                System.getProperty("os.name").lowercase()
            return when {
                osName == "linux" -> Linux
                else -> throw IllegalArgumentException("Unknown os: $osName")
            }
        }
    }
}