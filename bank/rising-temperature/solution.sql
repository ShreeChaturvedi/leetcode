-- rising-temperature | LC 197 | Easy | https://leetcode.com/problems/rising-temperature/
-- Dialect note: on LeetCode (MySQL) write the join condition as
--     ON DATEDIFF(cur.recordDate, prev.recordDate) = 1
-- SQLite has no DATEDIFF, so the portable form below uses julianday(); both mean
-- "prev is exactly the calendar day before cur". verify.py runs the julianday form.
--
-- The trap: "previous date" is not "previous id" and not "the row before it". The ids are
-- deliberately out of order relative to recordDate, and days can be missing entirely, so
-- neither id = id - 1 nor LAG() over an id ordering is correct. Self-join on the date being
-- exactly one day earlier, and never on the raw date being smaller (that would compare
-- against every earlier day, not yesterday).
SELECT cur.id AS id
FROM Weather cur
JOIN Weather prev
  ON julianday(cur.recordDate) - julianday(prev.recordDate) = 1
WHERE cur.temperature > prev.temperature;
