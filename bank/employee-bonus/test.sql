CREATE TABLE Employee (empId INT, name VARCHAR(255), supervisor INT, salary INT);
CREATE TABLE Bonus (empId INT, bonus INT);
-- The statement's fixture...
INSERT INTO Employee VALUES (3, 'Brad', NULL, 4000), (1, 'John', 3, 1000), (2, 'Dan', 3, 2000), (4, 'Thomas', 3, 4000);
INSERT INTO Bonus VALUES (2, 500), (4, 2000);
-- ...plus rows the statement does not have:
-- Eve has a bonus row whose value is explicitly NULL (a NULL join match, not a missing one).
-- Frank sits exactly on the 1000 boundary, which is "less than 1000" = false, so he is excluded.
-- Gina is at 999, the last value that qualifies.
INSERT INTO Employee VALUES (5, 'Eve', 3, 3000), (6, 'Frank', 3, 3000), (7, 'Gina', NULL, 3000);
INSERT INTO Bonus VALUES (5, NULL), (6, 1000), (7, 999);
