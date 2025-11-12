CREATE TABLE Weather (id INT, recordDate DATE, temperature INT);
-- Statement sample, but with the ids shuffled out of date order: a solution that leans on
-- id ordering (id = id - 1, or LAG over id) gets this wrong while still "looking" right.
INSERT INTO Weather VALUES
  (4, '2015-01-01', 10),
  (1, '2015-01-02', 25),
  (3, '2015-01-03', 20),
  (2, '2015-01-04', 30),
-- A gap in the calendar: 01-06 is missing, so 01-07 has no yesterday and must not be
-- reported even though 30 > 20. This is what kills the "any earlier date" join.
  (7, '2015-01-05', 20),
  (5, '2015-01-07', 30),
-- Month boundary, and an equal temperature (strictly greater only, so 8 is not reported).
  (8, '2015-01-31', 15),
  (6, '2015-02-01', 15),
  (9, '2015-02-02', 16);
