create table toast_notifications (
  notification_id uuid not null references notifications(id),
  title text not null,
  body text not null,

  primary key (notification_id),

  constraint toast_notifications_title_length_check check (length(title) < 64),
  constraint toast_notifications_body_length_check check (length(body) < 512)
);