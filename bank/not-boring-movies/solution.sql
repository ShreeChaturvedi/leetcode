-- not-boring-movies | LC 620 | Easy | https://leetcode.com/problems/not-boring-movies/
-- Dialect: MySQL on LeetCode. % and != and ORDER BY are the same in SQLite, so this runs unchanged.
--
-- Three separate things have to be right and the sample only checks one of them properly:
--   1. odd id. id % 2 = 1 (or id & 1). MySQL % on positive ints is fine; ids are a primary key
--      here so there are no negatives to worry about, where % would give -1 rather than 1.
--   2. description = 'boring' EXACTLY, not "contains boring". NOT LIKE '%boring%' also passes the
--      sample, and then wrongly drops a movie described as 'not boring at all'.
--   3. ORDER BY rating DESC is part of the required output, not a nicety. Without it the rows come
--      back in id order and the sample happens to be close enough to look plausible.
--
-- The fixture in test.sql is built so each of those three failures produces a different wrong
-- answer: see the header of test.sql for which row kills which query.
SELECT id, movie, description, rating
FROM Cinema
WHERE id % 2 = 1
  AND description != 'boring'
ORDER BY rating DESC;
