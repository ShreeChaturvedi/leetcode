-- employee-bonus | LC 577 | Easy | https://leetcode.com/problems/employee-bonus/
-- Dialect: MySQL on LeetCode. Plain ANSI LEFT JOIN + IS NULL, so SQLite runs it unchanged.
--
-- Two ways to lose the employees who have no bonus row, and the sample catches neither:
--   1. INNER JOIN drops them before any filter runs. It must be a LEFT JOIN off Employee.
--   2. `WHERE b.bonus < 1000` alone still drops them, because NULL < 1000 is NULL, not TRUE, and
--      WHERE keeps only TRUE. The `OR b.bonus IS NULL` arm is what puts Brad and John back.
-- Equivalent: WHERE IFNULL(b.bonus, 0) < 1000. The explicit IS NULL says the intent out loud.
SELECT e.name, b.bonus
FROM Employee e
LEFT JOIN Bonus b ON e.empId = b.empId
WHERE b.bonus < 1000 OR b.bonus IS NULL;
