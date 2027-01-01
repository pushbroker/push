package push.gateway.data

import org.jetbrains.exposed.v1.core.and
import org.jetbrains.exposed.v1.core.eq
import org.jetbrains.exposed.v1.r2dbc.Query
import org.jetbrains.exposed.v1.r2dbc.insert
import org.jetbrains.exposed.v1.r2dbc.select
import push.gateway.data.schema.ApplicationsTable
import push.types.ApplicationName
import push.types.ProjectId

class ApplicationsRepository {
    companion {
        internal fun selectId(
            projectId: ProjectId,
            applicationName: ApplicationName,
        ): Query =
            ApplicationsTable
                .select(ApplicationsTable.id)
                .where(
                    (ApplicationsTable.projectId eq projectId.value)
                            and (ApplicationsTable.name eq applicationName.value),
                )
    }

    suspend fun insert(
        projectId: ProjectId,
        applicationName: ApplicationName,
    ) {
        ApplicationsTable.insert {
            it[ApplicationsTable.projectId] = projectId.value
            it[ApplicationsTable.name] = applicationName.value
        }
    }
}