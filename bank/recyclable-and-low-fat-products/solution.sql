-- recyclable-and-low-fat-products | LC 1757 | Easy | https://leetcode.com/problems/recyclable-and-low-fat-products/
-- Dialect: MySQL on LeetCode. Plain WHERE, so SQLite runs it unchanged.
--
-- The only trap is the column type: low_fats and recyclable are ENUM('Y','N'), not booleans.
-- `WHERE low_fats AND recyclable` compiles in MySQL and is wrong: an ENUM in a boolean context
-- casts by its ordinal (1 for 'Y', 2 for 'N'), so both values are truthy and every row comes back.
-- Compare against the literal 'Y'.
SELECT product_id
FROM Products
WHERE low_fats = 'Y' AND recyclable = 'Y';
