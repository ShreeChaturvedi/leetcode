-- Fixture for rearrange-products-table. Products 0 and 1 are the sample; 2 and 3 are added.
-- What kills what:
--
--   Product 1, store2 NULL (from the sample)   The one NULL the statement gives you. Enough to
--                     catch a query with no filter at all, not enough to catch a query with the
--                     filter on only one branch.
--
--   Product 2, all three NULL   Contributes zero rows. A missing filter on any single branch shows
--                     up here as an extra (2, 'storeN', NULL) row, so the fixture pins all three
--                     arms, not just store2.
--
--   Product 3, store1 = 0 and store3 = 0, store2 NULL   A price of 0 must survive. MySQL's
--                     `WHERE store1` truthiness test and `WHERE store1 > 0` both drop these two
--                     rows while still passing every other product, which is exactly the kind of
--                     filter that looks equivalent to IS NOT NULL and is not.
--
--   Products 1 and 3 both priced 70/0 in store1 and store3   Repeated prices across products, so a
--                     stray UNION (instead of UNION ALL) has something to collapse if the query is
--                     ever written without product_id in the projection.
--
-- Expected: 7 rows. Product 0 gives three, product 1 gives two, product 2 gives none, product 3
-- gives two.
CREATE TABLE Products (
    product_id INT,
    store1     INT,
    store2     INT,
    store3     INT
);

INSERT INTO Products VALUES
    (0, 95,   100,  105),
    (1, 70,   NULL, 80),    -- sample: store2 missing
    (2, NULL, NULL, NULL),  -- no rows at all
    (3, 0,    NULL, 0);     -- price 0 is a price, not a missing value
