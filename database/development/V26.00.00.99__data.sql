do $$

declare cluster_id uuid := gen_random_uuid();
begin

insert into clusters (id, mq_subscription, public_key, api_token)
values (
  cluster_id,
  'any',
  '\xa7300d79e2f8e9e687409ceb6de88a1005fb7d63ce6dffc20d97bb2d7466e625'::bytea,
  '\x000102030405060708090a0b0c0d0e0f0c09060300'::bytea
);

insert into hubs (cluster_id, ip_address, ws_port)
values (cluster_id, '127.0.0.1', 8082);

end;
$$;