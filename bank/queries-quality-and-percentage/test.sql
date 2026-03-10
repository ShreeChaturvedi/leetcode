-- Fixture for queries-quality-and-percentage. The six Dog/Cat rows are the sample; the rest is added
-- to kill a wrong query that still passes it. What kills what:
--
--   GROUP SIZES 3 / 4 / 3, NOT ALL 3   The sample gives Dog and Cat three rows each, so
--                     `... * 100.0 / (SELECT COUNT(*) FROM Queries)` returns 33.33 for both and
--                     looks right. Here Cat has 4 rows and the table has 10 non-NULL rows, so a
--                     global denominator gives Dog 10.00 instead of 33.33.
--
--   Cat 'Persian' 4 1   Cat's second poor row, taking Cat to 2/4 = 50.00. Separates Cat from Dog so
--                     the two groups can no longer share an answer by accident.
--
--   Cat 'Siamese' 3 3   rating EXACTLY 3, must not count as poor. With `rating <= 3` Cat becomes
--                     3/4 = 75.00. (In the sample this row exists but Cat's total is 3, so <= 3
--                     gives 66.67 and only looks like a rounding difference.)
--
--   Bird, no poor rows  poor_query_percentage must be 0.00, not NULL and not a missing row. Kills
--                     SUM(rating < 3) written as COUNT(rating < 3) (counts every row) and any form
--                     that filters poor rows in WHERE, which would drop Bird from the output.
--
--   Bird 'Crow' 500 5   position at the stated maximum of 500, rating at the maximum of 5, so
--                     rating/position = 0.01. Under integer division that term is 0 and Bird's
--                     quality drops from 1.34 to 1.33: a one-cent error, exactly the kind that
--                     survives review. Dog's 'Mule' 200/1 does the same, more loudly.
--
--   Bird 'Parrot' 2 4 TWICE   The statement says the table may have duplicate rows. Both copies must
--                     count, so DISTINCT anywhere changes Bird's quality to (2 + 0.01)/2 = 1.01.
--
--   NULL query_name     Must not appear in the output. Without the IS NOT NULL filter a fourth row
--                     comes back with an empty name.
--
-- Correct answer, computed from the definition:
--   Dog  quality (5/1 + 5/2 + 1/200) / 3 = 7.505/3   = 2.5016... -> 2.50   poor 1/3 -> 33.33
--   Cat  quality (2/5 + 3/3 + 4/7 + 1/4) / 4 = 2.2214/4 = 0.5553... -> 0.56   poor 2/4 -> 50.00
--   Bird quality (4/2 + 5/500 + 4/2) / 3 = 4.01/3   = 1.3366... -> 1.34   poor 0/3 -> 0.00
-- Every one of those three needs real rounding (2.5016 -> 2.50, 0.5553 -> 0.56, 1.3366 -> 1.34), so
-- truncation to 2 places gives 0.55 and 1.33 and fails.
-- expected.txt records SQLite's float rendering (2.5, 50.0, 0.0) of what LeetCode prints as
-- 2.50 / 50.00 / 0.00.
CREATE TABLE Queries (
    query_name VARCHAR(30),
    result     VARCHAR(50),
    position   INT,
    rating     INT
);

INSERT INTO Queries VALUES
    ('Dog',  'Golden Retriever', 1,   5),
    ('Dog',  'German Shepherd',  2,   5),
    ('Dog',  'Mule',             200, 1),
    ('Cat',  'Shirazi',          5,   2),
    ('Cat',  'Siamese',          3,   3),   -- rating exactly 3: not poor
    ('Cat',  'Sphynx',           7,   4),
    ('Cat',  'Persian',          4,   1),   -- makes Cat 4 rows and 2 poor
    ('Bird', 'Parrot',           2,   4),
    ('Bird', 'Parrot',           2,   4),   -- exact duplicate row, must count twice
    ('Bird', 'Crow',             500, 5),   -- position at the stated max
    (NULL,   'Ghost',            10,  1);   -- must be excluded from the output
