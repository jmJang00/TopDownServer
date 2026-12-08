-- Derived from src/GameDBTask.cpp, src/GameDBTask.h and src/Player.h.
-- The existing MySQL CreateGameDB.sql confirms the nickname length and uniqueness.
-- Run once against an empty game database. Existing objects cause a rollback.
BEGIN;

CREATE TABLE public.account
(
    -- Shared account ID from accountdb, supplied by CreateAccountTaskSync.
    -- PostgreSQL cannot enforce a foreign key across these two databases.
    account_id integer PRIMARY KEY,
    nickname varchar(45) NOT NULL UNIQUE,
    level integer NOT NULL DEFAULT 0,
    exp integer NOT NULL DEFAULT 0
);

-- logdb is a schema in mydb, so existing logdb.monitorlog_YYYYMM names resolve.
CREATE SCHEMA logdb;
CREATE TABLE logdb.monitorlog_template
(
    -- SaveLogTask formats local wall-clock time without a time zone.
    logtime timestamp(0) without time zone NOT NULL,
    serverno integer NOT NULL,
    type smallint NOT NULL CHECK (type BETWEEN 0 AND 255),
    -- C++ unsigned int values require bigint in PostgreSQL.
    avr bigint NOT NULL CHECK (avr BETWEEN 0 AND 4294967295),
    min bigint NOT NULL CHECK (min BETWEEN 0 AND 4294967295),
    max bigint NOT NULL CHECK (max BETWEEN 0 AND 4294967295),
    cnt bigint NOT NULL CHECK (cnt BETWEEN 0 AND 4294967295)
);

DO $$
BEGIN
    EXECUTE format(
        'CREATE TABLE logdb.%I (LIKE logdb.monitorlog_template INCLUDING ALL)',
        'monitorlog_' || to_char(CURRENT_DATE, 'YYYYMM'));
END
$$;

COMMENT ON TABLE public.account IS
    'TopDownServer GameDBTask: account_id is assigned by AccountServer; no local identity';
COMMENT ON TABLE logdb.monitorlog_template IS
    'SaveLogTask monthly table template; unsigned counters stored as bigint';

COMMIT;
