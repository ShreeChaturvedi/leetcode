-- big-countries | LC 595 | Easy | https://leetcode.com/problems/big-countries/
-- Dialect: MySQL on LeetCode. Plain ANSI, so SQLite runs it unchanged.
--
-- The only trap is the connective: "big" is area >= 3e6 OR population >= 25e6, not AND.
-- The sample hides the difference, because in it every big country qualifies on population
-- alone (Algeria's area is 2381741, under the threshold), so an AND query returns 0 rows and
-- an area-only query returns 0 rows. The fixture adds a country that qualifies on area only
-- and one that qualifies on both, which is what separates OR from AND from either half.
-- Output columns are name, population, area, in that order, not the table's column order.
SELECT name, population, area
FROM World
WHERE area >= 3000000 OR population >= 25000000;
