-- duplicate-emails | LC 182 | Easy | https://leetcode.com/problems/duplicate-emails/
-- Dialect: MySQL on LeetCode. Plain ANSI GROUP BY / HAVING, so SQLite runs it unchanged.
--
-- Aggregate first, filter the groups after. HAVING is the point of the problem: WHERE runs before
-- grouping and cannot see COUNT(*), so `WHERE COUNT(*) > 1` is a syntax error, not a slow query.
--
-- The email column is the grouping key AND the output, so no aggregate function is applied to it;
-- every other column (id) is deliberately not selected, since a group of duplicates has several
-- ids and there is no sensible one to show.
--
-- Three ways to get it wrong:
--
--  1. THE SELF-JOIN WITHOUT DISTINCT. The other obvious answer is
--        SELECT p1.email AS Email FROM Person p1 JOIN Person p2
--          ON p1.email = p2.email AND p1.id <> p2.id;
--     Correct on membership, wrong on shape: an email held by c rows produces c*(c-1) joined rows,
--     so a@b.com comes back twice on the statement's own sample and the tripled email in the
--     fixture comes back six times. DISTINCT fixes it, and then it is doing the same work as
--     GROUP BY with more reads.
--
--  2. GROUPING BY THE PRIMARY KEY TOO. `GROUP BY email, id` makes every group exactly one row
--     (id is unique), so HAVING COUNT(*) > 1 matches nothing and the query returns empty.
--
--  3. THE ALIAS. The required output column is `Email` with a capital E while the table column is
--     `email`. MySQL column names are case-insensitive so an unaliased query is accepted, but the
--     alias is what the expected header asks for; write it.
--
-- COUNT(*) vs COUNT(email): identical here only because the statement guarantees email is never
-- NULL. COUNT(email) skips NULLs, so on a nullable column it would undercount a group of NULLs.
-- No DISTINCT is needed on the outer SELECT: GROUP BY already emits one row per distinct email.
SELECT email AS Email
FROM Person
GROUP BY email
HAVING COUNT(*) > 1;
