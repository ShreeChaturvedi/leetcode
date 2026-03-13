-- average-selling-price | LC 1251 | Easy | https://leetcode.com/problems/average-selling-price/
-- Dialect: MySQL on LeetCode. Written to run unchanged under SQLite too, which forces the explicit
-- * 1.0 below (see note 2).
--
-- A weighted average, joined on a date RANGE rather than on a key. Each UnitsSold row has to find the
-- one Prices row for the same product whose window contains its purchase_date, and the answer is
-- SUM(units * price) / SUM(units), not AVG(price).
--
-- Four ways to get it wrong:
--
--  1. LEFT JOIN, NOT INNER JOIN, DRIVEN FROM Prices. "If a product does not have any sold units, its
--     average selling price is assumed to be 0" -- that product still has to appear, with 0.00. An
--     INNER JOIN drops it, and the statement's own sample cannot catch that because both of its
--     products sold. Driving from UnitsSold instead has the mirror bug: a product priced but never
--     sold vanishes.
--
--  2. INTEGER DIVISION. units and price are both INT, so SUM(units * price) / SUM(units) is int / int.
--     MySQL's `/` always produces a decimal, but SQLite (and most other engines) truncates, turning
--     800 / 115 into 6 instead of 6.96. `* 1.0` forces float everywhere and changes nothing on
--     LeetCode.
--
--  3. WEIGHTED, NOT PLAIN, AVERAGE. AVG(p.price) over the joined rows answers a different question:
--     for product 1 that is (5 + 20) / 2 = 12.50 against the true 6.96. The units are the weights and
--     they are wildly unequal (100 vs 15).
--
--  4. DIVISION BY ZERO WHEN units SUMS TO 0. A product can have sold rows that all record 0 units.
--     Then the denominator is 0, and both MySQL and SQLite return NULL for x/0 rather than raising.
--     NULL is not the required 0.00, so the IFNULL has to wrap the whole quotient, not just the
--     numerator. It covers case 1 at the same time: no matched rows makes SUM(...) NULL as well.
--
-- BETWEEN is inclusive on both ends, which is what "the period from start_date to end_date" means: a
-- purchase exactly on start_date or end_date counts. Periods for one product never overlap, so each
-- sold row matches at most one price and the join cannot double count.
--
-- ROUND(..., 2) is required by the statement. On LeetCode the result is a DECIMAL printed as 6.96 and
-- 0.00; SQLite returns a float, so verify.py sees 0.0 where LeetCode shows 0.00, and expected.txt
-- records SQLite's rendering. The trailing zero is a display artifact, not a different value.
SELECT p.product_id,
       ROUND(IFNULL(SUM(u.units * p.price) * 1.0 / SUM(u.units), 0), 2) AS average_price
FROM Prices p
LEFT JOIN UnitsSold u
       ON u.product_id = p.product_id
      AND u.purchase_date BETWEEN p.start_date AND p.end_date
GROUP BY p.product_id;
