create table clusters (
  id uuid primary key,
  mq_subscription varchar(3) not null,
  public_key bytea not null,
  api_token bytea not null,

  constraint clusters_public_key_length_check check (length(public_key) = 32),
  constraint clusters_api_token_length_check check (length(api_token) = 21)
);