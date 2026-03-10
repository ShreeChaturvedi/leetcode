-- queries-quality-and-percentage | LC 1211 | Easy | https://leetcode.com/problems/queries-quality-and-percentage/
-- Dialect: MySQL on LeetCode. Written to run unchanged under SQLite too, which forces the explicit
-- * 1.0 / * 100.0 below (see note 1).
--
-- Two aggregates over the same group, and four separate ways to get it wrong:
--
--  1. INTEGER DIVISION. rating and position are both INT. MySQL's `/` always produces a decimal, so
--     `AVG(rating / position)` is right there and wrong here: SQLite (and most other engines) does
--     integer division, and 5 / 200 becomes 0. Multiplying one side by 1.0 forces float in both and
--     changes nothing on LeetCode. Same for the percentage: SUM(...) / COUNT(*) is int / int.
--
--  2. AVERAGE OF RATIOS, NOT RATIO OF SUMS. quality is AVG(rating/position), not
--     SUM(rating)/SUM(position). For Dog those are 2.50 and 11/203 = 0.05. The wording "the average
--     of the ratio" is doing real work.
--
--  3. THE DENOMINATOR IS THE GROUP, NOT THE TABLE. "the percentage of all queries with rating less
--     than 3" means all queries with THIS query_name. The statement's own example hides it: Dog and
--     Cat both have exactly 3 rows and both answers come out 33.33, so a global COUNT(*) over the
--     whole table looks correct on the sample. The fixture gives the groups different sizes.
--
--  4. rating < 3, STRICTLY. "rating less than 3 is a poor query", so a rating of exactly 3 is not
--     poor. <= 3 also passes nothing in particular and quietly inflates every percentage.
--
-- Both outputs are ROUNDed to 2 places, which is part of the required answer and not cosmetic:
-- without it Dog's quality prints as 2.5016666... . On LeetCode the ROUND result is a DECIMAL and
-- displays as 2.50 / 33.33; SQLite returns a float, so verify.py sees 2.5 and 33.33 and expected.txt
-- records those. The trailing-zero difference is a rendering artifact, not a wrong answer.
--
-- query_name IS NOT NULL: the schema does not declare query_name NOT NULL, and a row with no query
-- name is not a query, so it must not become its own output group. Harmless when no NULLs exist.
SELECT query_name,
       ROUND(AVG(rating * 1.0 / position), 2) AS quality,
       ROUND(SUM(CASE WHEN rating < 3 THEN 1 ELSE 0 END) * 100.0 / COUNT(*), 2)
           AS poor_query_percentage
FROM Queries
WHERE query_name IS NOT NULL
GROUP BY query_name;
