-- replace-employee-id-with-the-unique-identifier | LC 1378 | Easy | https://leetcode.com/problems/replace-employee-id-with-the-unique-identifier/
-- Dialect: MySQL on LeetCode. Plain ANSI LEFT JOIN, so SQLite runs it unchanged.
--
-- The join direction is the whole problem. "If a user does not have a unique ID just show null"
-- means Employees is the side that must survive: every employee row appears, and unique_id comes
-- back NULL when EmployeeUNI has no match. An INNER JOIN drops Alice and Bob entirely, and it
-- still returns three correct-looking rows, which is why the wrong answer feels right.
-- Direction matters too: EmployeeUNI LEFT JOIN Employees preserves the wrong table.
-- No COALESCE, no IFNULL: the NULL is the answer, not something to paper over.
SELECT eu.unique_id, e.name
FROM Employees e
LEFT JOIN EmployeeUNI eu ON e.id = eu.id;
