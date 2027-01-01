create table sessions (
  id uuid primary key,
  public_key bytea not null,

  constraint sessions_public_key_length_check check (length(public_key) = 32)
);