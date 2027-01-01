create table deliveries (
  notification_id uuid not null references notifications(id),
  session_id uuid not null references sessions(id),
  status smallint not null,

  primary key (notification_id, session_id)
);