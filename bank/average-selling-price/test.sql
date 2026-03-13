-- Fixture for average-selling-price. Products 1 and 2 are the sample; products 3-6 exist to kill
-- queries that still pass it. What kills what:
--
--   PRODUCT 3, priced but never sold   Must appear with 0, not be missing and not be NULL. An INNER
--                     JOIN drops it; IFNULL applied only to the numerator leaves NULL / NULL = NULL.
--                     The sample has no such product, which is why this bug survives review.
--
--   PRODUCT 4, sold twice with units = 0   SUM(units) = 0, so the quotient is a division by zero.
--                     MySQL and SQLite both answer NULL rather than raising, so the query silently
--                     returns NULL unless the IFNULL wraps the whole division. The statement's rule
--                     ("if a product does not have any sold units its average is 0") covers this: the
--                     answer is 0, not NULL and not a dropped row.
--
--   PRODUCT 5, purchases exactly on start_date and end_date   BETWEEN is inclusive, so both count and
--                     the average is 9. Writing the range as `> start_date AND < end_date` matches
--                     neither row and product 5 collapses to 0.
--
--   PRODUCT 5, a purchase on 2019-05-01, outside every price window   It has no price, so it must be
--                     excluded entirely. Counting it would need a price to multiply by; a query that
--                     drives FROM UnitsSold and left-joins Prices keeps the row with a NULL price and
--                     gets 9 for the numerator but 120 for the denominator, giving 1.5.
--
--   PRODUCT 6, an exact duplicate UnitsSold row   The statement says UnitsSold may contain duplicate
--                     rows, so both copies count: (5*10 + 5*10 + 10*20) / 20 = 15. Any DISTINCT put
--                     in to "clean up" the join gives (5*10 + 10*20) / 15 = 16.67.
--
--   PRODUCT 6, two price periods with very different prices   Each sold row must pick up the price of
--                     ITS OWN window (10 in January, 20 in February). Product 6 alone does not prove
--                     the date predicate is there: dropping it matches all three sold rows against
--                     both periods and still yields 15 by symmetry. Product 1 is the one that catches
--                     it, going from 6.96 to 2875/230 = 12.5. Product 6 is here for the duplicate row.
--
-- Correct answers, from the definition SUM(units * price) / SUM(units):
--   1  (100*5 + 15*20) / 115 = 800/115  = 6.9565... -> 6.96   (real rounding, not truncation)
--   2  (200*15 + 30*30) / 230 = 3900/230 = 16.9565... -> 16.96
--   3  no sold rows                                    -> 0
--   4  0 units sold, 0/0                               -> 0
--   5  (10*9 + 10*9) / 20                              -> 9
--   6  (5*10 + 5*10 + 10*20) / 20                      -> 15
-- Under integer division 1 and 2 come out 6 and 16, so the * 1.0 is load bearing.
-- expected.txt records SQLite's float rendering (0.0, 9.0, 15.0) of what LeetCode prints as
-- 0.00 / 9.00 / 15.00.
CREATE TABLE Prices (
    product_id INT,
    start_date DATE,
    end_date   DATE,
    price      INT
);

CREATE TABLE UnitsSold (
    product_id    INT,
    purchase_date DATE,
    units         INT
);

INSERT INTO Prices VALUES
    (1, '2019-02-17', '2019-02-28', 5),
    (1, '2019-03-01', '2019-03-22', 20),
    (2, '2019-02-01', '2019-02-20', 15),
    (2, '2019-02-21', '2019-03-31', 30),
    (3, '2019-01-01', '2019-12-31', 42),   -- priced, never sold
    (4, '2019-01-01', '2019-06-30', 7),    -- sold, but zero units
    (5, '2019-04-01', '2019-04-30', 9),    -- boundary dates
    (6, '2019-01-01', '2019-01-31', 10),
    (6, '2019-02-01', '2019-02-28', 20);

INSERT INTO UnitsSold VALUES
    (1, '2019-02-25', 100),
    (1, '2019-03-01', 15),
    (2, '2019-02-10', 200),
    (2, '2019-03-22', 30),
    (4, '2019-02-01', 0),                  -- SUM(units) = 0 for product 4
    (4, '2019-03-01', 0),
    (5, '2019-04-01', 10),                 -- exactly start_date
    (5, '2019-04-30', 10),                 -- exactly end_date
    (5, '2019-05-01', 100),                -- outside every window, no price, must be ignored
    (6, '2019-01-15', 5),
    (6, '2019-01-15', 5),                  -- exact duplicate, must count twice
    (6, '2019-02-15', 10);
