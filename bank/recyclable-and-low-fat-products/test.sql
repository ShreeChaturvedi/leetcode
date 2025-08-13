CREATE TABLE Products (product_id INT, low_fats VARCHAR(1), recyclable VARCHAR(1));
-- Rows 0-4 are the fixture from the statement.
INSERT INTO Products VALUES (0, 'Y', 'N'), (1, 'Y', 'Y'), (2, 'N', 'Y'), (3, 'Y', 'Y'), (4, 'N', 'N');
-- Extra: a NULL in each flag column. NULL = 'Y' is unknown, so neither row may appear.
INSERT INTO Products VALUES (5, NULL, 'Y'), (6, 'Y', NULL);
