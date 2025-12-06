-- consecutive-numbers | LC 180 | Medium | https://leetcode.com/problems/consecutive-numbers/
-- Dialect: MySQL on LeetCode. Plain ANSI self-joins, so SQLite runs it unchanged.
--
-- The condition is three consecutive IDs holding the same num, so anchor on the first row of the
-- triple and join the two rows that must follow it. Joining on id+1 and id+2 (not on row order) is
-- the whole point: LIMIT/OFFSET or a bare LAG over an unordered scan quietly assumes the rows come
-- out in id order, which SQL never promises.
-- DISTINCT is not optional. A run of four equal values contains two overlapping triples and would
-- otherwise report the number twice.
-- Sibling solution with window functions, same semantics, one pass instead of two joins:
--   SELECT DISTINCT num AS ConsecutiveNums FROM (
--     SELECT num, LAG(num) OVER (ORDER BY id) p, LEAD(num) OVER (ORDER BY id) n,
--            LAG(id) OVER (ORDER BY id) pi, LEAD(id) OVER (ORDER BY id) ni, id FROM Logs) t
--   WHERE num = p AND num = n AND pi = id - 1 AND ni = id + 1;
-- It needs those extra id checks precisely because "previous row" is not "previous id".
SELECT DISTINCT l1.num AS ConsecutiveNums
FROM Logs l1
JOIN Logs l2 ON l2.id = l1.id + 1 AND l2.num = l1.num
JOIN Logs l3 ON l3.id = l1.id + 2 AND l3.num = l1.num;
