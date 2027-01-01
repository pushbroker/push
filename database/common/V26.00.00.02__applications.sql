create table applications (
  id uuid primary key,
  project_id uuid not null references projects(id),
  name varchar(32) not null,

  unique (project_id, name)
);