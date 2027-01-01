create table sessions_links (
  id uuid primary key,
  session_id uuid not null references sessions(id),
  cluster_id uuid not null references clusters(id),
  api_token bytea not null,
  version varchar(10) not null,

  unique(api_token),
  constraint sessions_links_api_token_length_check check (length(api_token) = 21)
);