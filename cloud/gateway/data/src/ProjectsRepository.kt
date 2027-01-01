package push.gateway.data

import kotlinx.coroutines.flow.map
import kotlinx.coroutines.flow.singleOrNull
import org.jetbrains.exposed.v1.core.eq
import org.jetbrains.exposed.v1.r2dbc.select
import push.gateway.data.schema.ProjectsTable
import push.types.ProjectId
import push.types.ProjectName

class ProjectsRepository {
    class FindByNameRow(
        val id: ProjectId,
        val name: ProjectName,
    )

    suspend fun findByName(
        projectName: ProjectName,
    ): FindByNameRow? =
        ProjectsTable
            .select(
                ProjectsTable.id,
                ProjectsTable.name,
            )
            .where(ProjectsTable.name eq projectName.value)
            .map {
                FindByNameRow(
                    id = ProjectId(it[ProjectsTable.id].value),
                    name = ProjectName(it[ProjectsTable.name]),
                )
            }
            .singleOrNull()
}