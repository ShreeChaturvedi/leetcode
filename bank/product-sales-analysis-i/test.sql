-- Fixture for product-sales-analysis-i. sale_ids 1, 2, 7 and products 100/200/300 are the sample;
-- the rest is added to kill a wrong query that still passes the sample. What kills what:
--
--   product 300 'Samsung', zero sales   Must NOT appear. Kills
--                     `FROM Product p LEFT JOIN Sales s`, `FROM Sales s RIGHT JOIN Product p`, and
--                     any FULL/OUTER shape: each emits Samsung|NULL|NULL. The sample already has
--                     this row, but its expected output only shows the absence, so it is easy to
--                     "fix" a failing outer join by adding DISTINCT and never notice.
--   product 400 'Pixel', zero sales     A second unsold product, so an outer join produces two
--                     spurious rows rather than one and cannot be mistaken for a rounding artifact.
--   sale_ids 3 and 4  Same product (100), same year (2010), same price (5000), different quantity.
--                     Two output rows that are identical in all three selected columns. Kills
--                     SELECT DISTINCT and any GROUP BY product_name, year, price. (sale_id, year) is
--                     the primary key, so two sale_ids sharing a year is legal input.
--   sale_id 5         Product 200 again at a DIFFERENT price (9500) in a different year. Kills
--                     anything that treats price as a per-product constant (MAX(price), a join back
--                     to a per-product price, SELECT DISTINCT product_name, price).
--
-- Every sale_id is distinct from every product_id (1..5 vs 100..400) so a query that joins on the
-- wrong column returns zero rows rather than accidentally working.
-- Correct answer: 6 rows, including Nokia|2010|5000 TWICE.
CREATE TABLE Sales (
    sale_id    INT,
    product_id INT,
    year       INT,
    quantity   INT,
    price      INT,
    PRIMARY KEY (sale_id, year)
);
CREATE TABLE Product (
    product_id   INT PRIMARY KEY,
    product_name VARCHAR(10)
);

INSERT INTO Sales VALUES
    (1, 100, 2008, 10, 5000),
    (2, 100, 2009, 12, 5000),
    (3, 100, 2010,  8, 5000),   -- identical output row to sale_id 4
    (4, 100, 2010,  3, 5000),   -- identical output row to sale_id 3
    (5, 200, 2012,  4, 9500),   -- same product as sale 7, different price
    (7, 200, 2011, 15, 9000);

INSERT INTO Product VALUES
    (100, 'Nokia'),
    (200, 'Apple'),
    (300, 'Samsung'),           -- never sold
    (400, 'Pixel');             -- never sold
