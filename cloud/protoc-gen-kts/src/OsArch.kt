internal enum class OsArch(val value: String) {
    Amd64("x86_64"),
    ;

    companion {
        fun current(): OsArch {
            val osArch: String =
                System.getProperty("os.arch").lowercase()
            return when {
                osArch.contains("amd64") -> Amd64
                else -> throw IllegalArgumentException("Unknown arch: $osArch")
            }
        }
    }
}