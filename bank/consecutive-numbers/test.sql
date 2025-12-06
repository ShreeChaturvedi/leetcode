CREATE TABLE Logs (id INT PRIMARY KEY, num VARCHAR(255));
-- ids 1-7 are the fixture from the problem statement: '1' runs three times, '2' only twice.
INSERT INTO Logs VALUES (1, '1'), (2, '1'), (3, '1'), (4, '2'), (5, '1'), (6, '2'), (7, '2');
-- '3' appears three times but never consecutively, and '4' twice: neither may be reported.
INSERT INTO Logs VALUES (8, '3'), (9, '4'), (10, '3'), (11, '4'), (12, '3');
-- '5' runs four times: two overlapping triples, so a query without DISTINCT returns it twice.
INSERT INTO Logs VALUES (13, '5'), (14, '5'), (15, '5'), (16, '5');
-- three consecutive NULLs: NULL = NULL is unknown, so the join must not match them.
INSERT INTO Logs VALUES (17, NULL), (18, NULL), (19, NULL);
