-- Fixture for count-salary-categories. The official sample is not reused verbatim, because it can
-- only test one thing at a time: its empty category is Average, and the two boundary values that
-- matter (20000 and 50000) both belong to Average. Keeping a category empty AND pinning both
-- boundaries means the empty one has to be High instead. What each row kills:
--
--   12747         The one Low account from the official sample, kept so the sample's shape is here.
--   19999         One below the cut. Kills Low written as income <= 20000, which would also swallow
--                 the 20000 row and report Low 3 / Average 2.
--   20000         Average's INCLUSIVE lower bound. Kills Average written as income > 20000: that
--                 leaves 20000 in no category at all, so Average reports 2 and the three counts
--                 stop summing to 5. This is the boundary the statement spells out and the one
--                 people drop.
--   35000         Interior Average. Nothing clever, it just keeps the three counts distinct
--                 (2, 3, 0) so a query that computes the right numbers but attaches them to the
--                 wrong category labels cannot pass by coincidence.
--   50000         Average's INCLUSIVE upper bound. Kills High written as income >= 50000, which
--                 would report High 1 / Average 2 instead of High 0 / Average 3.
--
--   no High row   The point of the whole problem. GROUP BY over a CASE expression returns two rows
--                 here, never three, so any such query fails on the row count alone rather than on
--                 a value. An OUTER JOIN or UNION ALL formulation returns High Salary|0.
--
-- No NULL income and no duplicate account_id: account_id is the primary key and the statement gives
-- income as a plain int, so a fixture with either would be testing a table LeetCode never supplies.
-- Negative income is not excluded by the statement, but it lands in Low with no special handling
-- and would not separate any query, so it is left out.
--
-- Correct answer, any order: Low Salary|2, Average Salary|3, High Salary|0.
CREATE TABLE Accounts (account_id INT PRIMARY KEY, income INT);

INSERT INTO Accounts VALUES (7, 20000);   -- Average, inclusive lower bound
INSERT INTO Accounts VALUES (2, 12747);   -- Low, from the official sample
INSERT INTO Accounts VALUES (9, 50000);   -- Average, inclusive upper bound
INSERT INTO Accounts VALUES (5, 19999);   -- Low, one below the cut
INSERT INTO Accounts VALUES (4, 35000);   -- Average, interior
