-- product-sales-analysis-i | LC 1068 | Easy | https://leetcode.com/problems/product-sales-analysis-i/
-- Dialect: MySQL on LeetCode. A plain inner join, so SQLite runs it unchanged.
--
-- "for each sale_id in the Sales table" is the whole specification, and it rules out two things that
-- both pass the sample:
--   * The join is driven by Sales, not by Product. A product with no sales must not appear, so
--     LEFT JOIN Product -> Sales (or RIGHT JOIN from Sales) is wrong: it emits the unsold product
--     with NULL year and NULL price. Product 300 in the sample exists precisely to catch this, and
--     the sample's expected output silently omits it.
--   * One output row PER SALE, so no DISTINCT and no GROUP BY. Nothing stops two different sale_ids
--     from being the same product in the same year at the same price, and then the three selected
--     columns are byte-identical. DISTINCT collapses them and loses a row.
-- Sales.product_id is a foreign key into Product, so every sale has a match and LEFT JOIN from Sales
-- would give the same answer; the inner join says what is meant.
-- price is per unit and is reported as-is. quantity is not asked for and must not be multiplied in.
SELECT p.product_name, s.year, s.price
FROM Sales s
JOIN Product p ON p.product_id = s.product_id;
