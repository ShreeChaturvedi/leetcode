-- triangle-judgement | LC 610 | Easy | https://leetcode.com/problems/triangle-judgement/
-- Dialect: MySQL on LeetCode. Plain CASE over comparisons, so SQLite runs it unchanged.
--
-- Every row is reported, none are filtered, so this is a projection with a computed fourth column,
-- not a WHERE. Writing WHERE x + y > z AND ... returns only the triangles and drops the 'No' rows.
--
-- The condition is the strict triangle inequality, and all three pairs must be checked. Checking
-- only one pair is not enough unless you already know which side is the largest, and SQL has no
-- notion of "the largest one" here without a GREATEST/LEAST rewrite, so the three-way AND is the
-- honest form. It also reads the same whichever column happens to hold the long side, which the
-- sample already exercises: 13/15/30 has the long side in z, and a fixture row puts it in x.
--
-- Strict > , not >= . A degenerate row like 1/2/3 satisfies 1 + 2 >= 3 and is not a triangle: the
-- three segments lie flat on a line with zero area. >= passes both sample rows, so only a
-- degenerate row in the fixture separates the two.
--
-- Column names are graded: x, y, z, triangle. The CASE needs the AS triangle alias, since MySQL
-- would otherwise name the column with the whole expression text.
SELECT
    x,
    y,
    z,
    CASE WHEN x + y > z AND x + z > y AND y + z > x THEN 'Yes' ELSE 'No' END AS triangle
FROM Triangle;
