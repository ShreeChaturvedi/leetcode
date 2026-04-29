-- Fixture for user-activity-for-the-past-30-days-i. The first eleven rows are the sample from the
-- statement; everything after it exists to kill a wrong query that still passes that sample.
-- What kills what:
--
--   USER 5, TWO SESSIONS ON 2019-07-21   The sample gives every user exactly one session, so
--                     COUNT(DISTINCT session_id) returns 2 and 2 and looks identical to the right
--                     answer. Here 2019-07-21 has users {2, 3, 5} but sessions {2, 4, 10, 11}, so
--                     counting sessions gives 4 instead of 3. (COUNT(*) is already dead on the
--                     sample: user 1 has three rows on 2019-07-20 and that day's answer is 2.)
--
--   USER 6 ON 2019-06-27   One day BEFORE the window. The window is 30 days ending 2019-07-27
--                     inclusively, i.e. 2019-06-28..2019-07-27, so this row must be excluded.
--                     DATE_SUB('2019-07-27', INTERVAL 30 DAY) lands on 2019-06-27 and lets it in,
--                     adding a fifth output row. The sample cannot catch that: its only out-of-window
--                     row is user 4 on 2019-06-25, a month early, which both the 29-day and the
--                     30-day window reject.
--
--   USER 7 ON 2019-06-28, TWICE   The first day IN the window, so it must produce a row with 1. An
--                     exclusive lower bound (`> DATE_SUB(..., INTERVAL 29 DAY)`) drops it. The row is
--                     duplicated verbatim because the schema says the table may have duplicate rows:
--                     two identical rows are still one active user, so the count must stay 1.
--
--   USER 8 ON 2019-07-27   The anchor date itself. "ending 2019-07-27 inclusively" means this row
--                     counts; `< '2019-07-27'` or a window ending the day before loses it.
--
--   USER 9 ON 2019-07-28   One day AFTER the anchor. Must be excluded, which is what makes the upper
--                     bound load-bearing: `WHERE activity_date >= '2019-06-28'` with no upper bound
--                     passes every other row in this fixture and still fails on this one.
--
--   USER 2 ACROSS 2019-07-20 AND 2019-07-21 (from the sample)   The same user active on two days
--                     counts once per day, not once overall. Any DISTINCT applied across the whole
--                     table rather than within the group breaks here.
--
--   ACTIVITY TYPES     All four enum values appear inside the window. The note says any of them
--                     counts as activity, so there must be no filter on activity_type at all -- in
--                     particular not `WHERE activity_type = 'open_session'`, which would still return
--                     2019-07-20 and 2019-07-21 with plausible-looking numbers.
--
-- Correct answer, by hand:
--   2019-06-28  users {7}          -> 1
--   2019-07-20  users {1, 2}       -> 2
--   2019-07-21  users {2, 3, 5}    -> 3
--   2019-07-27  users {8}          -> 1
-- Excluded entirely: 2019-06-25 (user 4), 2019-06-27 (user 6), 2019-07-28 (user 9).
CREATE TABLE Activity (
    user_id       INT,
    session_id    INT,
    activity_date DATE,
    activity_type VARCHAR(20)   -- ENUM('open_session','end_session','scroll_down','send_message') on LeetCode
);

INSERT INTO Activity VALUES
    -- the sample from the statement
    (1, 1, '2019-07-20', 'open_session'),
    (1, 1, '2019-07-20', 'scroll_down'),
    (1, 1, '2019-07-20', 'end_session'),
    (2, 4, '2019-07-20', 'open_session'),
    (2, 4, '2019-07-21', 'send_message'),
    (2, 4, '2019-07-21', 'end_session'),
    (3, 2, '2019-07-21', 'open_session'),
    (3, 2, '2019-07-21', 'send_message'),
    (3, 2, '2019-07-21', 'end_session'),
    (4, 3, '2019-06-25', 'open_session'),
    (4, 3, '2019-06-25', 'end_session'),
    -- one user, two sessions, same day: kills COUNT(DISTINCT session_id)
    (5, 10, '2019-07-21', 'open_session'),
    (5, 11, '2019-07-21', 'open_session'),
    -- one day before the window: must be excluded (kills INTERVAL 30 DAY)
    (6, 20, '2019-06-27', 'open_session'),
    -- first day of the window, duplicated row: must be included, and counted once
    (7, 21, '2019-06-28', 'open_session'),
    (7, 21, '2019-06-28', 'open_session'),
    -- the anchor date itself: inclusive
    (8, 22, '2019-07-27', 'scroll_down'),
    -- one day after the anchor: must be excluded
    (9, 23, '2019-07-28', 'open_session');
