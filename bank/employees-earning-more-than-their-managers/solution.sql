-- employees-earning-more-than-their-managers | LC 181 | Easy | https://leetcode.com/problems/employees-earning-more-than-their-managers/
-- Dialect: MySQL on LeetCode. Plain ANSI self-join, so SQLite runs it unchanged.
--
-- Self-join the table to itself: e is the employee, m is the same table read as "the manager row".
-- Two things decide right from almost-right:
--   1. The output column must be named Employee. The grader compares headers, so `SELECT e.name`
--      alone fails a query that returns the correct rows.
--   2. Managers have managerId NULL. `e.managerId = m.id` is NULL for those rows, which is not TRUE,
--      so an INNER JOIN drops them with no explicit IS NOT NULL. Switch this to a LEFT JOIN and the
--      unmatched rows come back with m.salary NULL, where `e.salary > NULL` is again not TRUE, so
--      they still drop. Both work; the inner join says what is meant.
SELECT e.name AS Employee
FROM Employee e
JOIN Employee m ON e.managerId = m.id
WHERE e.salary > m.salary;
