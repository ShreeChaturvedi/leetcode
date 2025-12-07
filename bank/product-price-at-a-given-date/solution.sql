-- product-price-at-a-given-date | LC 1164 | Medium | https://leetcode.com/problems/product-price-at-a-given-date/
-- Dialect: MySQL on LeetCode. ROW_NUMBER and IFNULL exist in MySQL 8 and SQLite, so this runs in both.
--
-- The trap is "Initially, all products have price 10". A product whose every change_date is AFTER
-- 2019-08-16 has no row in the filtered set at all, so any query that only ranks rows with
-- change_date <= the target silently drops it. It must still be reported, at price 10.
-- So: rank the changes up to the target per product, then LEFT JOIN that onto the full list of
-- product ids and IFNULL the miss to 10. The LEFT JOIN is what keeps the untouched products.
WITH latest AS (
    SELECT product_id,
           new_price,
           ROW_NUMBER() OVER (PARTITION BY product_id ORDER BY change_date DESC) AS rn
    FROM Products
    WHERE change_date <= '2019-08-16'
)
SELECT p.product_id,
       IFNULL(l.new_price, 10) AS price
FROM (SELECT DISTINCT product_id FROM Products) p
LEFT JOIN latest l
       ON l.product_id = p.product_id AND l.rn = 1;
