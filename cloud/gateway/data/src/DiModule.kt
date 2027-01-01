package push.gateway.data

import io.r2dbc.pool.ConnectionPool
import io.r2dbc.pool.ConnectionPoolConfiguration
import io.r2dbc.spi.ConnectionFactories
import io.r2dbc.spi.ConnectionFactory
import io.r2dbc.spi.ConnectionFactoryOptions
import org.jetbrains.exposed.v1.core.vendors.DatabaseDialect
import org.jetbrains.exposed.v1.core.vendors.PostgreSQLDialect
import org.jetbrains.exposed.v1.r2dbc.R2dbcDatabase
import org.jetbrains.exposed.v1.r2dbc.R2dbcDatabaseConfig
import org.koin.core.module.Module
import org.koin.core.module.dsl.singleOf
import org.koin.dsl.module
import kotlin.time.toJavaDuration

fun createDiModule(
    dbConfig: DatabaseConfig,
): Module =
    module {
        factory<R2dbcDatabase> {
            R2dbcDatabase.connect(
                connectionFactory = createConnectionPool(dbConfig),
                databaseConfig = R2dbcDatabaseConfig {
                    explicitDialect = getDatabaseDialect(dbConfig)
                },
            )
        }
        registerRepositories()
    }

private fun createConnectionPool(dbConfig: DatabaseConfig): ConnectionPool {
    val connectionFactory: ConnectionFactory =
        ConnectionFactories.get(
            ConnectionFactoryOptions.builder()
                .option(ConnectionFactoryOptions.DRIVER, dbConfig.driver)
                .option(ConnectionFactoryOptions.HOST, dbConfig.host)
                .option(ConnectionFactoryOptions.DATABASE, dbConfig.name)
                .option(ConnectionFactoryOptions.USER, dbConfig.username)
                .option(ConnectionFactoryOptions.PASSWORD, dbConfig.password)
                .build(),
        )
    val poolConfiguration: ConnectionPoolConfiguration =
        ConnectionPoolConfiguration.builder(connectionFactory)
            .initialSize(dbConfig.initPoolSize)
            .maxSize(dbConfig.maxPoolSize)
            .maxIdleTime(dbConfig.maxIdleTime.toJavaDuration())
            .maxAcquireTime(dbConfig.maxAcquireTime.toJavaDuration())
            .build()
    return ConnectionPool(poolConfiguration)
}

private fun getDatabaseDialect(dbConfig: DatabaseConfig): DatabaseDialect =
    when (dbConfig.driver) {
        "postgresql" -> PostgreSQLDialect()
        else -> error("Unknown dialect $dbConfig")
    }

private fun Module.registerRepositories() {
    singleOf(::ApplicationsRepository)
    singleOf(::ClustersRepository)
    singleOf(::DeliveriesRepository)
    singleOf(::HubsRepository)
    singleOf(::NotificationsRepository)
    singleOf(::ProjectsRepository)
    singleOf(::SessionsLinksRepository)
    singleOf(::SessionsRepository)
}