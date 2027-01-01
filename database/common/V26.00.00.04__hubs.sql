create table hubs (
  cluster_id uuid not null references clusters(id),
  ip_address inet not null,
  ws_port int not null,

  constraint hubs_port_range_check check (ws_port between 0x1 and 0xffff)
);