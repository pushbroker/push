create table projects (
  id uuid primary key,
  name varchar(32) not null,

  unique (name)
);