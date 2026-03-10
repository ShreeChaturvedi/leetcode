-- Fixture for confirmation-rate. Users 2, 3, 6, 7 are the sample; 10, 11, 12 are added to kill a
-- wrong query that still passes it. What kills what:
--
--   user 6, no Confirmations rows at all   Rate 0.00. Kills INNER JOIN, kills JOIN in either
--                     direction from Confirmations, kills GROUP BY c.user_id (which buckets user 6
--                     into a NULL group and emits NULL instead of 6), and kills a bare
--                     SUM(...)/COUNT(...) with no IFNULL, which returns NULL for this user.
--
--   user 3, two requests, both timeout    Rate 0.00 as well, but for a different reason, and this is
--                     the row that separates the two. Any query that filters `action = 'confirmed'`
--                     in WHERE drops user 3 entirely while still printing user 6 correctly, so the
--                     output is short by exactly one row.
--
--   user 2, 1 of 2    0.50. Under integer division SUM/COUNT is 0, so this is the row that catches a
--                     missing * 1.0.
--
--   user 7, 3 of 3    1.00. Catches a swapped numerator/denominator, which would give 0.33 here.
--
--   user 10, 1 of 3   0.3333... -> 0.33. Rounds DOWN.
--   user 11, 2 of 3   0.6666... -> 0.67. Rounds UP, so truncating to two places gives 0.66 and
--                     fails. The sample has no rate that needs rounding at all: 0, 0, 1, 0.5 are all
--                     exact, so a solution with no ROUND passes it.
--
--   user 12, one confirmation timestamped BEFORE the signup   Rate 1.00. The statement imposes no
--                     ordering between a signup and its confirmations, so a query that adds
--                     `AND c.time_stamp > s.time_stamp` to the join is inventing a rule; it turns
--                     user 12 into 0.00.
--
-- Correct answer: 2 -> 0.50, 3 -> 0.00, 6 -> 0.00, 7 -> 1.00, 10 -> 0.33, 11 -> 0.67, 12 -> 1.00.
-- expected.txt records SQLite's float rendering (0.5, 0.0, 1.0) of what LeetCode prints as
-- 0.50 / 0.00 / 1.00.
CREATE TABLE Signups (
    user_id    INT PRIMARY KEY,
    time_stamp DATETIME
);
CREATE TABLE Confirmations (
    user_id    INT,
    time_stamp DATETIME,
    action     VARCHAR(9),          -- MySQL ENUM('confirmed','timeout'); SQLite has no ENUM type
    PRIMARY KEY (user_id, time_stamp)
);

INSERT INTO Signups VALUES
    (3,  '2020-03-21 10:16:13'),
    (7,  '2020-01-04 13:57:59'),
    (2,  '2020-07-29 23:09:44'),
    (6,  '2020-12-09 10:39:37'),    -- never requested a confirmation
    (10, '2020-05-01 00:00:00'),
    (11, '2020-05-02 00:00:00'),
    (12, '2020-06-01 12:00:00');

INSERT INTO Confirmations VALUES
    (3,  '2021-01-06 03:30:46', 'timeout'),
    (3,  '2021-07-14 14:00:00', 'timeout'),
    (7,  '2021-06-12 11:57:29', 'confirmed'),
    (7,  '2021-06-13 12:58:28', 'confirmed'),
    (7,  '2021-06-14 13:59:27', 'confirmed'),
    (2,  '2021-01-22 00:00:00', 'confirmed'),
    (2,  '2021-02-28 23:59:59', 'timeout'),
    (10, '2021-03-01 00:00:00', 'confirmed'),
    (10, '2021-03-02 00:00:00', 'timeout'),
    (10, '2021-03-03 00:00:00', 'timeout'),
    (11, '2021-04-01 00:00:00', 'confirmed'),
    (11, '2021-04-02 00:00:00', 'confirmed'),
    (11, '2021-04-03 00:00:00', 'timeout'),
    (12, '2020-01-15 09:00:00', 'confirmed');   -- predates user 12's signup, on purpose
