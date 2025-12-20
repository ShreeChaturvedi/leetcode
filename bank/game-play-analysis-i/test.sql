-- The statement declares (player_id, event_date) as the primary key. It is deliberately left
-- off here: with that index in place SQLite satisfies `GROUP BY player_id` by walking the
-- index, so a bare `SELECT player_id, event_date ... GROUP BY player_id` returns the minimum
-- date by accident and the fixture stops discriminating. Without it, SQLite returns the
-- first-inserted row per group and that wrong query fails on players 4 and 6, as intended.
-- No row here duplicates a (player_id, event_date) pair, so the constraint is not needed.
CREATE TABLE Activity (
    player_id    INT,
    device_id    INT,
    event_date   DATE,
    games_played INT
);

-- Rows from the problem statement. Player 3 logs in from two different devices, so a query
-- that groups by (player_id, device_id) returns two rows for player 3 instead of one.
-- Player 3's first login also has games_played = 0, so a query filtering games_played > 0
-- reports 2018-07-03 for player 3.
INSERT INTO Activity VALUES (1, 2, '2016-03-01', 5);
INSERT INTO Activity VALUES (1, 2, '2016-05-02', 6);
INSERT INTO Activity VALUES (2, 3, '2017-06-25', 1);
INSERT INTO Activity VALUES (3, 1, '2016-03-02', 0);
INSERT INTO Activity VALUES (3, 4, '2018-07-03', 5);

-- Added: a player with four logins on four different days, inserted newest first. Anything
-- that takes an arbitrary or insertion-ordered row instead of MIN reports 2021-11-30 here.
-- The dates also straddle a year and a month boundary, so a string comparison that is not
-- zero-padded ISO would misorder them.
INSERT INTO Activity VALUES (4, 7, '2021-11-30', 3);
INSERT INTO Activity VALUES (4, 8, '2021-02-09', 1);
INSERT INTO Activity VALUES (4, 7, '2020-12-31', 0);
INSERT INTO Activity VALUES (4, 9, '2021-01-01', 9);

-- Added: a player with exactly one login, and one whose two logins are in the same month.
INSERT INTO Activity VALUES (5, 1, '2019-08-14', 2);
INSERT INTO Activity VALUES (6, 2, '2022-04-19', 4);
INSERT INTO Activity VALUES (6, 2, '2022-04-02', 0);
