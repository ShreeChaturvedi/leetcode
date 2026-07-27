-- count-salary-categories | LC 1907 | Medium | https://leetcode.com/problems/count-salary-categories/
-- Dialect: MySQL on LeetCode. Plain UNION ALL and COUNT(*), so SQLite runs it unchanged.
--
-- The whole problem is the sentence "The result table must contain all three categories. If there
-- are no accounts in a category, return 0." Every GROUP BY shape fails that, because GROUP BY can
-- only emit groups that exist in the data:
--
--   SELECT CASE WHEN income < 20000 THEN 'Low Salary' ... END AS category, COUNT(*) ...
--   FROM Accounts GROUP BY category
--
-- returns two rows on the official sample, not three. The missing category does not come back as 0,
-- it silently disappears, and the sample is exactly the input that exposes it (no account is in
-- [20000, 50000] there).
--
-- The fix is to make the three categories the driving side instead of the data. An aggregate with
-- no GROUP BY always returns exactly one row, and COUNT(*) over zero matching rows is 0, not NULL
-- and not "no row". So three unaggregated-scalar SELECTs stacked with UNION ALL give three rows
-- unconditionally, whatever is in the table. Same reason a LEFT JOIN from a hand-built category
-- list works; this is the shorter spelling of it and needs no COALESCE.
--
-- UNION ALL, not UNION. The three rows have distinct category labels so UNION would not actually
-- drop one, but it would pay for a dedup pass over the result for nothing.
--
-- Boundaries come straight from the statement and are asymmetric: Low is strictly < 20000, Average
-- is the INCLUSIVE range [20000, 50000], High is strictly > 50000. BETWEEN is inclusive on both
-- ends in MySQL and SQLite alike, which is what is wanted here.
--
-- Column names are graded: category and accounts_count. The first branch of a UNION supplies the
-- names for the whole result, so only that branch needs the aliases, but they are written on it
-- explicitly rather than inherited from a bare string literal.
SELECT 'Low Salary' AS category, COUNT(*) AS accounts_count
FROM Accounts
WHERE income < 20000
UNION ALL
SELECT 'Average Salary', COUNT(*)
FROM Accounts
WHERE income BETWEEN 20000 AND 50000
UNION ALL
SELECT 'High Salary', COUNT(*)
FROM Accounts
WHERE income > 50000;
