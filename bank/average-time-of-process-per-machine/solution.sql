-- average-time-of-process-per-machine | LC 1661 | Easy | https://leetcode.com/problems/average-time-of-process-per-machine/
-- Dialect: MySQL on LeetCode. Plain self join + AVG + ROUND, so SQLite runs it unchanged.
--
-- The row you want does not exist: a process is two rows, 'start' and 'end', and the duration is
-- the gap between them. A self join on (machine_id, process_id) rebuilds it as one row. Dropping
-- process_id from the join key still passes -- the cross terms cancel, since summing every
-- start/end pair on a machine gives k*(sum_end - sum_start) over k^2 rows -- but it is O(k^2) rows
-- per machine and it quietly stops being right the moment a start has no matching end.
-- AVG already divides by the process count, so no separate COUNT is needed. ROUND(x, 3) is the
-- "3 decimal places" requirement.
--
-- No-join alternative, one pass: signed timestamps.
--   SELECT machine_id,
--          ROUND(SUM(CASE WHEN activity_type = 'end' THEN timestamp ELSE -timestamp END)
--                / COUNT(DISTINCT process_id), 3) AS processing_time
--   FROM Activity GROUP BY machine_id;
--
-- expected.txt shows 0.0 and 2.0 where MySQL prints 0.000 and 2.000; that is SQLite rendering a
-- float, not a different value.
SELECT s.machine_id,
       ROUND(AVG(e.timestamp - s.timestamp), 3) AS processing_time
FROM Activity s
JOIN Activity e
  ON s.machine_id = e.machine_id
 AND s.process_id = e.process_id
WHERE s.activity_type = 'start'
  AND e.activity_type = 'end'
GROUP BY s.machine_id;
