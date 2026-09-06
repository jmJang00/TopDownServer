use mydb;

select * from account;

select account_id, nickname, level, exp from account;

insert into account (account_id, nickname, level, exp) values(60000, "Dummy_60000", 1, 0);

update account set level = 1, exp = 0 where account_id = 50002;

delete from account where account_id = 0;

use accountdb;

SELECT * FROM account;

INSERT INTO account (account_id, nickname, level, exp)
WITH
a AS
(
    SELECT 0 n UNION ALL SELECT 1 UNION ALL SELECT 2 UNION ALL SELECT 3
    UNION ALL SELECT 4 UNION ALL SELECT 5 UNION ALL SELECT 6 UNION ALL SELECT 7
    UNION ALL SELECT 8 UNION ALL SELECT 9
),
nums AS
(
    SELECT a.n + b.n * 10 + c.n * 100 + d.n * 1000 AS n
    FROM a
    CROSS JOIN a b
    CROSS JOIN a c
    CROSS JOIN a d
)
SELECT
    50000 + n,
    CONCAT('Dummy_', 50000 + n),
    1,
    0
FROM nums
WHERE n <= 10000;

SELECT COUNT(*)
FROM account
WHERE account_id BETWEEN 50000 AND 60000;