-- department-top-three-salaries | LC 185 | Hard | https://leetcode.com/problems/department-top-three-salaries/
-- Dialect: MySQL 8 on LeetCode. Window functions only, so SQLite runs it unchanged.
--
-- The insight is the word "unique": a high earner is someone in the top three *distinct* salaries
-- of their department, so ties share a rank and do not consume a slot. That makes DENSE_RANK the
-- only correct choice of the three ranking window functions.
--   IT pays 90000, 85000, 85000, 70000, 69000.
--   DENSE_RANK -> 1, 2, 2, 3, 4   keeps Max, Joe, Randy, Will          (correct)
--   RANK       -> 1, 2, 2, 4, 5   the tie burns rank 3, so Will is lost
--   ROW_NUMBER -> 1, 2, 3, 4, 5   cuts inside the tie, so Will is lost and the winner among the
--                                 two 85000 rows is arbitrary
--
-- The join must be an inner join from Employee to Department. Starting from Department with a LEFT
-- JOIN would emit a row for a department with no employees, which the statement does not ask for.
WITH ranked AS (
    SELECT departmentId,
           name,
           salary,
           DENSE_RANK() OVER (PARTITION BY departmentId ORDER BY salary DESC) AS rnk
    FROM Employee
)
SELECT d.name AS Department, r.name AS Employee, r.salary AS Salary
FROM ranked r
JOIN Department d ON r.departmentId = d.id
WHERE r.rnk <= 3;
