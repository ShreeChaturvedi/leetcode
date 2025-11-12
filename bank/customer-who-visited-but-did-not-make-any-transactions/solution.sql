-- customer-who-visited-but-did-not-make-any-transactions | LC 1581 | Easy | https://leetcode.com/problems/customer-who-visited-but-did-not-make-any-transactions/
-- Dialect: MySQL on LeetCode. Plain ANSI anti-join, so SQLite runs it unchanged.
--
-- The unit being counted is the VISIT, not the customer: a customer with two transaction-free
-- visits answers 2. So group after the anti-join, never dedupe customers first.
-- LEFT JOIN + IS NULL is the anti-join. Two ways to get it wrong:
--   1. NOT IN (SELECT visit_id FROM Transactions): if any row has a NULL visit_id the whole
--      predicate goes UNKNOWN and the query returns zero rows. NOT EXISTS is the safe rewrite.
--   2. COUNT(t.transaction_id) instead of COUNT(*): after the IS NULL filter that column is
--      always NULL, so every count comes back 0.
SELECT v.customer_id, COUNT(*) AS count_no_trans
FROM Visits v
LEFT JOIN Transactions t ON v.visit_id = t.visit_id
WHERE t.transaction_id IS NULL
GROUP BY v.customer_id;
