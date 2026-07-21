-- delete-duplicate-emails | LC 196 | Easy | https://leetcode.com/problems/delete-duplicate-emails/
-- Dialect: MySQL on LeetCode. This form also runs unchanged in SQLite, which is how it was checked.
--
-- A DELETE returns no rows, so expected.txt here lists the SURVIVING TABLE, not a query result.
-- verify.py runs test.sql, then this file, then post.sql, and diffs post.sql's rows. Without that
-- read-back an empty expected.txt would pass no matter what the statement did.
--
-- The insight: the keepers are exactly MIN(id) per email, so delete everything not in that set.
-- The derived table `AS keepers` is not decoration. MySQL raises error 1093 ("You can't specify
-- target table 'Person' for update in FROM clause") if a DELETE's subquery reads the table being
-- deleted from; wrapping it in a subquery materializes the keeper set first and MySQL accepts it.
-- SQLite has no such restriction, so the unwrapped version passes local testing and then fails on
-- the judge. The other common answer, MySQL's multi-table
--   DELETE p1 FROM Person p1 JOIN Person p2 ON p1.email = p2.email AND p1.id > p2.id;
-- is correct but MySQL-only syntax, so it cannot be checked here at all.
DELETE FROM Person
WHERE id NOT IN (
    SELECT keep_id
    FROM (SELECT MIN(id) AS keep_id FROM Person GROUP BY email) AS keepers
);
