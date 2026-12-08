-- PostgreSQL dummy game accounts, inclusive IDs 50000..60000 (10001 rows).
-- Connect to mydb before running this file; no MySQL USE statement is needed.
-- Existing matching accounts keep their level and exp when the script is rerun.
BEGIN;

DO $$
BEGIN
    IF current_database() <> 'mydb' THEN
        RAISE EXCEPTION 'Connect to mydb before running GameDBTest.sql';
    END IF;
END
$$;

INSERT INTO public.account (account_id, nickname, level, exp)
SELECT id, 'Dummy_' || id, 1, 0
FROM generate_series(50000, 60000) AS dummy(id)
ON CONFLICT (account_id) DO NOTHING;

-- Do not silently accept IDs already owned by accounts with other nicknames.
-- A conflicting nickname at another ID also causes a unique violation above.
DO $$
BEGIN
    IF EXISTS (
        SELECT FROM generate_series(50000, 60000) AS dummy(id)
        LEFT JOIN public.account a ON a.account_id = dummy.id
        WHERE a.nickname IS DISTINCT FROM 'Dummy_' || dummy.id
    ) THEN
        RAISE EXCEPTION 'Dummy account ID/nickname collision; seed transaction rolled back';
    END IF;
END
$$;

COMMIT;

SELECT count(*) AS dummy_account_count, min(account_id) AS first_id, max(account_id) AS last_id
FROM public.account
WHERE account_id BETWEEN 50000 AND 60000 AND nickname = 'Dummy_' || account_id;
