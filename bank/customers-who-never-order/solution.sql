-- customers-who-never-order | LC 183 | Easy | https://leetcode.com/problems/customers-who-never-order/
-- Dialect: MySQL on LeetCode. Plain ANSI anti-join, so SQLite runs it unchanged.
--
-- An anti-join: keep the left rows that found no partner. LEFT JOIN produces a row for every customer,
-- with the Orders columns NULL when nothing matched, and `WHERE o.id IS NULL` keeps exactly those.
--
-- Two things decide this problem:
--
--  1. THE NOT IN TRAP. The obvious answer is
--        SELECT name AS Customers FROM Customers WHERE id NOT IN (SELECT customerId FROM Orders);
--     and it is correct only while Orders.customerId has no NULLs. `x NOT IN (1, 3, NULL)` is
--     NOT (x = 1 OR x = 3 OR x = NULL), and `x = NULL` is UNKNOWN, so the whole predicate is UNKNOWN
--     rather than TRUE and the query returns ZERO ROWS for every customer. The schema calls
--     customerId a foreign key but does not declare it NOT NULL, and a nullable FK is legal. The
--     fixture has a NULL row for exactly this reason. NOT EXISTS and this LEFT JOIN are both immune.
--
--  2. TEST THE JOIN KEY FOR NULL, NOT AN ARBITRARY COLUMN. `WHERE o.id IS NULL` works because
--     Orders.id is the primary key and can never be NULL in a matched row. Testing a nullable column
--     instead would also pass customers whose real order happened to store a NULL there.
--
-- The output column must be named Customers, which collides with the table name; qualify with the
-- alias `c` so the reference stays unambiguous.
--
-- Duplicates: a customer with three orders produces three joined rows, but all three are dropped by
-- the IS NULL filter, so no DISTINCT is needed. It would be needed if the filter were inverted to
-- find customers who DID order.
SELECT c.name AS Customers
FROM Customers c
LEFT JOIN Orders o ON o.customerId = c.id
WHERE o.id IS NULL;
