CREATE TABLE Employee (id INT, salary INT);

-- Not the statement's sample. Every salary is identical, so there is no second distinct salary
-- and the answer is one row of NULL. This single fixture catches both classic wrong answers:
-- a query without DISTINCT returns 100, and a bare SELECT ... LIMIT 1 OFFSET 1 returns no rows.
-- The statement's own sample (100, 200, 300 -> 200) passes either of those, which is why it is
-- not the fixture; it was checked by hand against the same query.
INSERT INTO Employee VALUES (1, 100), (2, 100), (3, 100);
