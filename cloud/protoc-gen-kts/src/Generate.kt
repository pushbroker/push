import io.ktor.client.*
import io.ktor.client.plugins.*
import io.ktor.client.request.*
import io.ktor.client.statement.*
import io.ktor.http.*
import io.ktor.utils.io.*
import io.ktor.utils.io.streams.*
import kotlinx.coroutines.*
import kotlinx.coroutines.sync.Mutex
import kotlinx.coroutines.sync.withLock
import org.jetbrains.amper.plugins.Input
import org.jetbrains.amper.plugins.Output
import org.jetbrains.amper.plugins.TaskAction
import java.io.OutputStream
import java.io.RandomAccessFile
import java.nio.channels.FileChannel
import java.nio.channels.OverlappingFileLockException
import java.nio.file.Path
import java.time.Duration
import kotlin.io.path.*

private const val pluginName = "protoc-gen-kts"
private const val mavenUrl = "https://repo1.maven.org/maven2/"

private val mutex = Mutex()
private val currentOs = OsName.current()
private val currentArch = OsArch.current()

@TaskAction
fun generate(
    projectPath: String,
    @Input modulePath: Path,
    @Output generatedSourcesPath: Path,
    settings: Settings,
) {
    runBlocking {
        generateAsync(Path(projectPath), modulePath, generatedSourcesPath, settings)
    }
}

suspend fun generateAsync(
    projectPath: Path,
    modulePath: Path,
    generatedSourcesPath: Path,
    settings: Settings,
) {
    val cacheDirectory: Path =
        getUserCacheDirectory(currentOs)
            .resolve("protoc/kts")
            .createDirectories()

    val protocPath: Path =
        downloadFile(cacheDirectory, "com/google/protobuf", "protoc", settings)
    val pluginPath: Path =
        downloadFile(cacheDirectory, "io/github/cppism", pluginName, settings)

    @OptIn(ExperimentalPathApi::class)
    generatedSourcesPath.deleteRecursively()
    val protoPath: Path = modulePath.resolve(settings.protoPath)

    val processes: Sequence<Process> =
        protoPath.walk()
            .filter { path: Path ->
                path.fileName.extension == "proto"
            }
            .map { protoFilePath: Path ->
                val outputPath: Path =
                    generatedSourcesPath.resolve(protoFilePath.parent.relativeTo(protoPath))
                        .createDirectories()
                mutableListOf(
                    protocPath.absolutePathString(),
                    "--plugin=$pluginName=${pluginPath.absolutePathString()}",
                    "--kts_out=${outputPath.relativeTo(projectPath)}",
                    "--proto_path=${protoFilePath.parent.relativeTo(projectPath)}",
                ).apply {
                    addAll(
                        settings.includes.map { include: String ->
                            val path: Path =
                                if (include.startsWith("//"))
                                    projectPath.resolve(include.drop(2))
                                else
                                    modulePath.resolve(include)
                            "-I=${
                                path.resolve(settings.protoPath)
                                    .relativeTo(projectPath)
                            }"
                        },
                    )
                    add(protoFilePath.name)
                }.toList()
            }
            .map { command: List<String> ->
                println(command.joinToString(" "))
                ProcessBuilder(command)
                    .directory(projectPath.toFile())
                    .inheritIO()
            }
            .map(ProcessBuilder::start)

    if (
        !coroutineScope {
            processes
                .map { process ->
                    async {
                        process.waitFor(Duration.ofMillis(settings.protocTimeoutMs.toLong()))
                    }
                }
                .all { deferredResult: Deferred<Boolean> ->
                    deferredResult.await()
                }
        }
    )
        throw IllegalStateException()
}

private suspend fun downloadFile(
    cacheDirectory: Path,
    ns: String,
    product: String,
    settings: Settings,
): Path {
    val outputFile: Path =
        cacheDirectory.resolve(settings.version)
            .resolve(product)
    if (!outputFile.exists()) {
        mutex.withLock {
            val lockFile: Path = cacheDirectory.resolve(".lock")
            withFileLock(lockFile) {
                if (!outputFile.exists()) {
                    outputFile.parent.createDirectories()
                    HttpClient {
                        defaultRequest {
                            url(mavenUrl)
                        }
                        install(HttpTimeout) {
                            requestTimeoutMillis = settings.httpRequestTimeoutMs.toLong()
                        }
                    }.use { httpClient: HttpClient ->
                        val artifact = "$product-${settings.version}-${currentOs.value}-${currentArch.value}.exe"
                        httpClient.download(
                            "$ns/$product/${settings.version}/$artifact",
                            outputFile,
                        )
                    }
                }
            }
        }
    }
    outputFile.toFile().setExecutable(true)
    return outputFile
}

private suspend fun withFileLock(
    lockFile: Path,
    block: suspend () -> Unit,
) {
    withContext(Dispatchers.IO) {
        RandomAccessFile(lockFile.toFile(), "rw")
            .use { randomAccessFile: RandomAccessFile ->
                randomAccessFile.channel.use { fileChannel: FileChannel ->
                    do {
                        var exception: OverlappingFileLockException? = null
                        try {
                            fileChannel.lock().use {
                                block()
                            }
                        } catch (cause: OverlappingFileLockException) {
                            exception = cause
                        }
                    } while (exception != null)
                }
            }
    }
}

private suspend fun HttpClient.download(
    urlString: String,
    destinationFile: Path,
) {
    get(urlString).let { httpResponse: HttpResponse ->
        check(httpResponse.status == HttpStatusCode.OK) {
            "${httpResponse.call.request.url} returns ${httpResponse.status}"
        }
        destinationFile.outputStream()
            .use { outputStream: OutputStream ->
                httpResponse.bodyAsChannel()
                    .copyAndClose(outputStream.asByteWriteChannel())
            }
    }
}

private fun getUserCacheDirectory(os: OsName): Path {
    val home = System.getProperty("user.home")
    return when (os) {
        OsName.Linux -> {
            val xdgCache: String? = System.getenv("XDG_CACHE_HOME")
            if (xdgCache.isNullOrEmpty())
                Path(home, ".cache")
            else
                Path(xdgCache)
        }
    }
}