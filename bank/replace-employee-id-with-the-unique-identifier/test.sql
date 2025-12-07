CREATE TABLE Employees (id INT PRIMARY KEY, name VARCHAR(255));
CREATE TABLE EmployeeUNI (id INT, unique_id INT, PRIMARY KEY (id, unique_id));

-- The fixture from the statement.
INSERT INTO Employees VALUES (1, 'Alice'), (7, 'Bob'), (11, 'Meir'), (90, 'Winston'), (3, 'Jonathan');
INSERT INTO EmployeeUNI VALUES (3, 1), (11, 2), (90, 3);

-- Rows the statement does not have, each aimed at a way the query can be wrong:
--   42  an employee with a unique_id whose value collides with another employee's id (catches a
--       join written on the wrong column pair, e.g. e.id = eu.unique_id)
--   99  a unique_id row with NO matching employee: it must NOT appear in the output, which is what
--       a FULL/RIGHT join or a UNION would get wrong
--   5   two employees sharing a name, both with no unique_id: both rows must survive, so the answer
--       cannot be deduplicated with DISTINCT
INSERT INTO Employees VALUES (42, 'Zoe'), (5, 'Alice'), (6, 'Alice');
INSERT INTO EmployeeUNI VALUES (42, 7), (99, 42);
