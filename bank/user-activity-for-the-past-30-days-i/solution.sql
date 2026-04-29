-- user-activity-for-the-past-30-days-i | LC 1141 | Easy | https://leetcode.com/problems/user-activity-for-the-past-30-days-i/
-- Dialect: MySQL on LeetCode. Written to run unchanged under SQLite too (see note 3).
--
-- Four things decide this query, and only one of them is the GROUP BY:
--
--  1. DISTINCT USERS, NOT ROWS AND NOT SESSIONS. "the daily active user count", where "a user was
--     active on someday if they made at least one activity on that day". The table is one row per
--     ACTIVITY, and the schema says it may also contain duplicate rows, so COUNT(*) counts keystrokes
--     and not people. The statement's own sample kills COUNT(*) (user 1 has three rows on 2019-07-20
--     yet the answer for that day is 2), but it does NOT kill COUNT(DISTINCT session_id): every user
--     in the sample happens to have exactly one session, so sessions and users tie 2-2 on both days.
--     "Each session belongs to exactly one user" only rules out the reverse error. One user opening
--     two sessions in a day is legal and is one active user; test.sql adds that row.
--
--  2. THE WINDOW IS 29 DAYS BACK, NOT 30. "a period of 30 days ending 2019-07-27 inclusively" counts
--     the endpoint as one of the 30, so the window is 2019-06-28 .. 2019-07-27 inclusive on BOTH
--     ends. Subtracting 30 gives 2019-06-27 and quietly makes it 31 days. In MySQL the derived form
--     is DATE_SUB('2019-07-27', INTERVAL 29 DAY), which evaluates to exactly the literal below:
--
--         WHERE activity_date BETWEEN DATE_SUB('2019-07-27', INTERVAL 29 DAY) AND '2019-07-27'
--
--     The literal-date version is used here because DATE_SUB and INTERVAL do not exist in SQLite
--     (its spelling is DATE('2019-07-27', '-29 day'), which in turn does not exist in MySQL), and
--     BETWEEN two literals is the one form both engines accept unchanged. There is no anchor to
--     compute anyway: 2019-07-27 is hardcoded by the problem, not CURDATE().
--
--  3. THE UPPER BOUND IS REAL. Data after 2019-07-27 must be excluded, so `>= start` on its own is
--     wrong even though every date in the sample happens to be in the past relative to the anchor.
--     BETWEEN is inclusive on both sides in MySQL and SQLite alike, which is exactly what is wanted.
--     Comparing an ISO 'YYYY-MM-DD' date as a string is also safe in both: MySQL coerces the literals
--     to DATE, and SQLite's lexicographic order on that format matches chronological order.
--
--  4. DAYS WITH NO ACTIVITY ARE NOT ROWS. "Note that we do not care about days with zero active
--     users", so no calendar table and no LEFT JOIN. Grouping the existing rows is the whole answer,
--     and any day missing from Activity is simply absent from the output.
--
-- The output column is named `day` (a function name in MySQL, but legal as an alias) and holds
-- activity_date itself, so GROUP BY activity_date and SELECT activity_date AS day agree by
-- construction. Result order is free: the statement says any order.
SELECT activity_date AS day,
       COUNT(DISTINCT user_id) AS active_users
FROM Activity
WHERE activity_date BETWEEN '2019-06-28' AND '2019-07-27'
GROUP BY activity_date;
