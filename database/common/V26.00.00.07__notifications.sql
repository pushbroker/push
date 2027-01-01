create table notifications (
  id uuid primary key,
  application_id uuid not null references applications(id),
  session_id uuid references sessions(id),
  instance char(32),
  content text not null,

  constraint notifications_content_length_check check (length(content) < 64)
);