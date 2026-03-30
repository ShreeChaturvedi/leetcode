-- rearrange-products-table | LC 1795 | Easy | https://leetcode.com/problems/rearrange-products-table/
-- Dialect: MySQL on LeetCode. UNION ALL and string literals are ANSI, so SQLite runs it unchanged.
--
-- An unpivot: one wide row becomes up to three tall ones. MySQL has no UNPIVOT operator, so the
-- shape is one SELECT per column glued with UNION ALL. The store name is a literal, not data.
--
-- Two things to get right:
--
--  1. UNION ALL, not UNION. UNION deduplicates, which costs a sort and, more importantly, is a
--     silent behaviour change: two products at the same price in the same store are distinguished
--     only by product_id here, so nothing collides today, but the query would start hiding rows the
--     moment the output stopped carrying product_id. Say ALL and mean it.
--
--  2. The NULL filter goes on every branch. `... UNION ALL SELECT ... FROM Products WHERE store3 IS
--     NOT NULL` reads as if the trailing WHERE covers the whole thing; it does not, it binds to the
--     last SELECT only. Each arm needs its own. Dropping the filter emits (1, 'store2', NULL),
--     which the statement explicitly forbids.
--
-- Do not filter with a truthiness test (`WHERE store1` in MySQL) or `WHERE store1 > 0`: a price of
-- 0 is a price, and both of those drop it. IS NOT NULL is the only condition asked for.
SELECT product_id, 'store1' AS store, store1 AS price FROM Products WHERE store1 IS NOT NULL
UNION ALL
SELECT product_id, 'store2', store2 FROM Products WHERE store2 IS NOT NULL
UNION ALL
SELECT product_id, 'store3', store3 FROM Products WHERE store3 IS NOT NULL;
