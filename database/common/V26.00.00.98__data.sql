do $$

declare nil_id uuid := '00000000-0000-0000-0000-000000000000'::uuid;
begin

insert into projects (id, name)
values (nil_id, 'utcnow');

insert into applications (id, project_id, name)
values (nil_id, nil_id, 'pulse');

end;
$$;