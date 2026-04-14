-- Fixture for duplicate-emails. Ids 1-3 are the statement's sample; the rest is added to kill a
-- query that still passes it. Each wrong query below was run against THIS fixture and the result
-- recorded. What kills what:
--
--   g@h.com THREE TIMES (ids 5-7)   The sample's only duplicate appears exactly twice, so
--                     `HAVING COUNT(*) = 2` passes the sample and returns a@b.com only here.
--                     It also makes the DISTINCT-less self-join loud: c*(c-1) = 6 copies of
--                     g@h.com plus 2 of a@b.com, 8 rows instead of 2. (The sample alone already
--                     kills that query, at 2 rows instead of 1; this just makes it obvious.)
--
--   e@f.com ONCE (id 4)   A second non-duplicate, so the answer is not "everything but one row".
--                     `HAVING COUNT(*) >= 1` and a bare `SELECT DISTINCT email` return all 6
--                     distinct emails here.
--
--   aa@b.com, a@b.co (ids 8-9)   Near misses of a@b.com by one character at each end, each
--                     appearing once. They must not join the a@b.com group: anything matching on
--                     LIKE or on a substring instead of equality returns them: the self-join
--                     written with `p2.email LIKE '%' || p1.email || '%'` returns a@b.co as a
--                     duplicate, because 'a@b.co' is contained in 'a@b.com'.
--
--   NO NULL EMAIL     Deliberate. The statement guarantees email is not NULL, so a NULL row would
--                     test behaviour the judge never produces. That guarantee is also why
--                     COUNT(*) and COUNT(email) agree here.
--
-- Correct answer: a@b.com (2 rows), g@h.com (3 rows).
--
-- Wrong queries run against this fixture:
--   GROUP BY email HAVING COUNT(*) >= 1        -> 6 rows, every distinct email
--   GROUP BY email HAVING COUNT(*) = 2         -> 1 row, misses g@h.com
--   GROUP BY email, id HAVING COUNT(*) > 1     -> 0 rows
--   GROUP BY email HAVING COUNT(DISTINCT email) > 1  -> 0 rows (that count is always 1)
--   self-join on email with id <> id, no DISTINCT     -> 8 rows, a@b.com x2 and g@h.com x6
--   SELECT DISTINCT email FROM Person          -> 6 rows
--   self-join matching with LIKE '%email%', with DISTINCT  -> 3 rows, adds a@b.co
CREATE TABLE Person (id INT, email VARCHAR(255));

INSERT INTO Person VALUES
    (1, 'a@b.com'),
    (2, 'c@d.com'),
    (3, 'a@b.com'),
    (4, 'e@f.com'),    -- a second singleton
    (5, 'g@h.com'),
    (6, 'g@h.com'),
    (7, 'g@h.com'),    -- three copies: kills HAVING COUNT(*) = 2
    (8, 'aa@b.com'),   -- near miss, must not merge with a@b.com
    (9, 'a@b.co');     -- near miss on the other end
