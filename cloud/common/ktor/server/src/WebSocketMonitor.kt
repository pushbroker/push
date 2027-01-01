package push.ktor.server

import io.ktor.server.websocket.*
import io.ktor.websocket.*
import kotlinx.coroutines.delay
import kotlinx.coroutines.sync.Mutex
import kotlinx.coroutines.sync.withLock
import org.slf4j.Logger
import push.infrastructure.LoggerMdc
import push.infrastructure.LoggerMdc.Parameters
import kotlin.random.Random
import kotlin.time.Clock
import kotlin.time.Duration
import kotlin.time.Instant

class WebSocketMonitor {
    class Activity(
        val setLoggerMdc: Parameters.() -> Unit,
    ) {
        private var expectedPongData: ByteArray?

        var frameReceivedAt: Instant
            private set

        var pingSentAt: Instant?
            private set

        init {
            frameReceivedAt = Clock.System.now()
            expectedPongData = null
            pingSentAt = null
        }

        context(logger: Logger)
        fun frameReceived(frame: Frame) {
            logger.debug("Websocket ${frame.frameType.name} frame received")
            frameReceivedAt = Clock.System.now()
            if (frame is Frame.Pong && frame.data.contentEquals(expectedPongData)) {
                pingSentAt = null
                expectedPongData = null
            }
        }

        fun setPingSent(
            time: Instant,
            data: ByteArray,
        ) {
            pingSentAt = time
            expectedPongData = data
        }
    }

    companion {
        private const val PING_DATA_SIZE: Int = 8
    }

    private val _mutex = Mutex()
    private val _pingInterval: Duration
    private val _pongTimeout: Duration
    private val _sessions = mutableMapOf<WebSocketServerSession, Activity>()

    constructor(
        pingInterval: Duration,
        pongTimeout: Duration,
    ) {
        _pingInterval = pingInterval
        _pongTimeout = pongTimeout
    }

    context(logger: Logger)
    suspend fun start(): Nothing {
        while (true) {
            val currentTime: Instant = Clock.System.now()
            val pingPoint: Instant = currentTime - _pingInterval
            val pingData = Random.nextBytes(PING_DATA_SIZE)
            var minReceivedAt: Instant = currentTime
            val activePingsCount: Int =
                _mutex.withLock {
                    _sessions.filterValues { activity: Activity ->
                        if (activity.frameReceivedAt > pingPoint) {
                            minReceivedAt = minOf(minReceivedAt, activity.frameReceivedAt)
                            false
                        } else {
                            true
                        }
                    }
                }
                    .count { [session: WebSocketServerSession, activity: Activity] ->
                        LoggerMdc.contextParameters(activity.setLoggerMdc) {
                            val pingSentAt: Instant? = activity.pingSentAt
                            if (pingSentAt == null) {
                                activity.setPingSent(currentTime, pingData)
                                val frame = Frame.Ping(pingData)
                                logger.debug("Sending ${frame.frameType.name} frame")
                                session.send(frame)
                                true
                            } else if (currentTime - pingSentAt > _pongTimeout) {
                                logger.info("Closing due pong timeout")
                                session.close()
                                false
                            } else {
                                true
                            }
                        }
                    }
            val sleepDuration: Duration = _pingInterval - (currentTime - minReceivedAt)
            delay(
                if (activePingsCount == 0) {
                    sleepDuration
                } else {
                    minOf(sleepDuration, _pongTimeout)
                },
            )
        }
    }

    context(session: WebSocketServerSession)
    suspend fun watch(
        setLoggerMdc: Parameters.() -> Unit,
        block: suspend WebSocketServerSession.(Activity) -> Unit,
    ) {
        val activity = Activity(setLoggerMdc)
        _mutex.withLock {
            _sessions[session] = activity
        }
        try {
            session.block(activity)
        } finally {
            _mutex.withLock {
                _sessions.remove(session)
            }
        }
    }
}