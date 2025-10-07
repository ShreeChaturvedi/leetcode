-- second-highest-salary | LC 176 | Medium | https://leetcode.com/problems/second-highest-salary/
-- Dialect: MySQL on LeetCode. Plain scalar subquery, so SQLite runs it unchanged.
--
-- The whole problem is the empty case. When there is no second salary the answer must be ONE ROW
-- CONTAINING NULL, not an empty result. Written on its own,
--   SELECT DISTINCT salary FROM Employee ORDER BY salary DESC LIMIT 1 OFFSET 1
-- returns zero rows there and is judged wrong, while still passing the sample. Wrapping it as a
-- scalar subquery in the select list fixes exactly that: an outer SELECT with no FROM always emits
-- one row, and a scalar subquery matching nothing evaluates to NULL.
--
-- DISTINCT is the second trap. With salaries 100, 100, 100 an OFFSET 1 over the raw rows hands
-- back 100, but that is the first distinct salary, not the second.
--
-- Same two properties, aggregate form: MAX over an empty set is NULL, and an aggregate with no
-- GROUP BY always produces one row.
--   SELECT MAX(salary) AS SecondHighestSalary FROM Employee
--   WHERE salary < (SELECT MAX(salary) FROM Employee);
SELECT (
    SELECT DISTINCT salary
    FROM Employee
    ORDER BY salary DESC
    LIMIT 1 OFFSET 1
) AS SecondHighestSalary;
