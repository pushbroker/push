package push.mq

import com.google.api.gax.core.CredentialsProvider
import com.google.api.gax.core.NoCredentialsProvider
import com.google.api.gax.grpc.GrpcTransportChannel
import com.google.api.gax.rpc.FixedTransportChannelProvider
import com.google.api.gax.rpc.TransportChannelProvider
import io.grpc.ManagedChannel
import io.grpc.ManagedChannelBuilder
import java.util.concurrent.TimeUnit

abstract class MqClient {
    protected fun <TBuilder> TBuilder.setProviders(
        config: MqClientConfig,
        setChannelProvider: TBuilder.(TransportChannelProvider) -> TBuilder,
        setCredentialsProvider: TBuilder.(CredentialsProvider) -> TBuilder,
    ): TBuilder {
        if (config.endpoint != null) {
            val channel: ManagedChannel =
                ManagedChannelBuilder
                    .forTarget(config.endpoint)
                    .usePlaintext()
                    .build()
            try {
                val _ = setChannelProvider(
                    FixedTransportChannelProvider.create(
                        GrpcTransportChannel.create(channel),
                    ),
                )
                val _ = setCredentialsProvider(
                    NoCredentialsProvider.create(),
                )
            } catch (cause: Throwable) {
                channel.shutdown()
                channel.awaitTermination(config.shutdownDuration.inWholeSeconds, TimeUnit.SECONDS)
                throw cause
            }
        }
        return this
    }
}