CREATE TABLE Employee (id INT, name VARCHAR(255), salary INT, managerId INT);
-- Rows 1-4 are the statement's fixture. The rest are the ones that separate a correct join
-- from one that only looks right on the sample:
--   Janet earns exactly what her manager does -> strict > must exclude her
--   Randy out-earns his manager -> second row in the answer, so a query that stops at one fails
--   Will earns less than his manager Randy -> excluded
--   Ada has the highest salary in the table and NO manager -> must not appear
INSERT INTO Employee VALUES
  (1, 'Joe',   70000,  3),
  (2, 'Henry', 80000,  4),
  (3, 'Sam',   60000,  NULL),
  (4, 'Max',   90000,  NULL),
  (5, 'Janet', 90000,  4),
  (6, 'Randy', 95000,  4),
  (7, 'Will',  50000,  6),
  (8, 'Ada',   200000, NULL);
