-- Fixture for triangle-judgement. Rows 1-2 are the sample; the rest exist to kill a wrong query
-- that still passes the sample. What each block kills:
--
--   13/15/30, 10/20/15   The sample verbatim. Already kills the WHERE-clause version that filters
--                        instead of labelling: it drops the 13/15/30 'No' row entirely. Also kills
--                        a swapped CASE that prints Yes/No the wrong way round.
--   1/2/3, 1/1/2         Degenerate: two sides sum to exactly the third, so the segments lie flat
--                        and the answer is No. This is the only thing that separates > from >= ,
--                        which both sample rows agree on (13 + 15 = 28 < 30 and 10 + 15 = 25 > 20,
--                        neither is an equality).
--   3/10/7               The same equality with the long side in the middle column, so a query
--                        that only guards the x + y > z pair cannot get it right by luck.
--   13/30/15             x + y > z holds (43 > 15) but x + z > y fails (28 < 30). Kills any query
--                        that checks a single pair, or that assumes z is the largest side. The
--                        sample never needs this: in 13/15/30 the largest side really is z.
--   2/3/10               y + z > x and x + z > y both hold; only x + y > z fails. The mirror of
--                        the row above, so no single-pair check survives either row.
--   30/15/20             A real triangle with the largest side in x. Kills a query hard-coded to
--                        x + y > z alone in the other direction: that check passes here too, but
--                        paired with 13/30/15 above there is no single pair that gets both right.
--   5/5/5, 3/4/5         Equilateral and the classic right triangle: ordinary Yes rows so the
--                        answer is not just the constant 'No'.
--
-- (x, y, z) is the primary key on LeetCode, so no triple repeats and none is NULL. A fixture with
-- either would be testing a table the judge never supplies. The statement puts no bounds on the
-- values, so nothing here probes overflow or non-positive lengths.
--
-- Correct answer, any order: only 10/20/15, 30/15/20, 5/5/5 and 3/4/5 are Yes.
CREATE TABLE Triangle (x INT, y INT, z INT, PRIMARY KEY (x, y, z));

-- the sample
INSERT INTO Triangle VALUES (13, 15, 30);
INSERT INTO Triangle VALUES (10, 20, 15);

-- degenerate: a + b = c exactly, the row that separates > from >=
INSERT INTO Triangle VALUES (1, 2, 3);
INSERT INTO Triangle VALUES (1, 1, 2);
INSERT INTO Triangle VALUES (3, 10, 7);

-- the failing pair is not always (x, y) vs z
INSERT INTO Triangle VALUES (13, 30, 15);
INSERT INTO Triangle VALUES (2, 3, 10);

-- genuine triangles, including one with the longest side first
INSERT INTO Triangle VALUES (30, 15, 20);
INSERT INTO Triangle VALUES (5, 5, 5);
INSERT INTO Triangle VALUES (3, 4, 5);
