-- confirmation-rate | LC 1934 | Medium | https://leetcode.com/problems/confirmation-rate/
-- Dialect: MySQL on LeetCode. IFNULL, NULLIF and CASE all exist in SQLite, so this runs unchanged.
--
-- The output is one row per SIGNUP, not one row per user who ever requested a confirmation. So:
--
--  1. LEFT JOIN, driven by Signups. "The confirmation rate of a user that did not request any
--     confirmation messages is 0" is a whole sentence about one row, user 6, and an inner join drops
--     it silently. Signups is the left side because Confirmations.user_id is a foreign key into it,
--     so every confirmation has a signup but not the other way round.
--
--  2. The filter on 'confirmed' goes inside the aggregate, never in WHERE. `WHERE c.action =
--     'confirmed'` also deletes user 3, who made two requests that both timed out and whose rate is
--     a genuine 0.00, not an absent row. Same for putting it in the ON clause: that keeps the row
--     but then the denominator counts only confirmed messages and every rate becomes 1.00 or 0.00.
--
--  3. COUNT(c.user_id), not COUNT(*), for the denominator. After a LEFT JOIN a user with no
--     confirmations still produces one row with every c column NULL, so COUNT(*) is 1 and the rate
--     is 0/1. Being honest about this one: 0/1 is 0.00, which is the required answer, so COUNT(*)
--     also passes. It just gets there by accident. COUNT over the nullable joined column returns a
--     real 0 and states the intent, and NULLIF then turns that 0 denominator into NULL rather than
--     leaning on the engine's divide-by-zero behaviour, with IFNULL putting the required 0 back.
--     Dropping the IFNULL is a real failure: user 6 comes back NULL instead of 0.00.
--
--  4. Integer division again: SUM(...) and COUNT(...) are both integers, so 1/2 truncates to 0 under
--     SQLite. * 1.0 forces float and is a no-op on MySQL.
--
-- ROUND(..., 2) is required by the statement. On LeetCode the result is a DECIMAL and prints as
-- 0.50 / 1.00 / 0.00; SQLite returns a float, so verify.py sees 0.5 / 1.0 / 0.0 and expected.txt
-- records those. Rates that need real rounding (1/3 -> 0.33, 2/3 -> 0.67) are in the fixture so the
-- ROUND is actually exercised.
--
-- No time comparison anywhere: nothing in the statement says a confirmation must follow its signup,
-- so joining with `AND c.time_stamp > s.time_stamp` invents a constraint.
SELECT s.user_id,
       ROUND(IFNULL(SUM(CASE WHEN c.action = 'confirmed' THEN 1 ELSE 0 END) * 1.0
                    / NULLIF(COUNT(c.user_id), 0), 0), 2) AS confirmation_rate
FROM Signups s
LEFT JOIN Confirmations c ON c.user_id = s.user_id
GROUP BY s.user_id;
