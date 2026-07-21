-- Fixture for find-followers-count. Users 0, 1, 2 are the sample; the rest exist to kill a wrong
-- query that still passes the sample. What each block kills:
--
--   users 0,1,2       The sample verbatim. Already kills GROUP BY follower_id (it reports 0 -> 2,
--                     1 -> 2 and no row for 2, since 0 and 1 each follow two people) and
--                     COUNT(DISTINCT user_id), which is 1 for every group while user 2 has 2.
--   follower 99       Appears only as a follower, never as a user_id. Kills the query that builds
--                     the user list from both columns and reports 0 for the ones with no
--                     followers: it emits a spurious 99|0 row. The sample cannot catch this, its
--                     follower ids {0,1} are a subset of its user ids {0,1,2}.
--   user 3 (4 rows)   The most followers but not the largest id, so counts are not monotonic in
--                     user_id. Kills ORDER BY followers_count, which passes the sample only
--                     because 1,1,2 there happens to agree with 0,1,2.
--   user 10 (1 row)   Two-digit id with one follower. Kills any ordering that compares user_id as
--                     text ('10' < '2'), and being last-but-one by value while first by nothing
--                     in particular, it also breaks ties in the count-ordered query above.
--
-- Rows are inserted in scrambled order on purpose. That does not prove anything under SQLite,
-- which sorts GROUP BY output ascending anyway, so verify.py cannot fail a query that omits
-- ORDER BY user_id. MySQL can and does return groups in other orders; the ORDER BY stays.
--
-- No duplicate (user_id, follower_id) pair and no NULL follower_id: both are excluded by the
-- primary key, so a fixture containing them would be testing a table LeetCode never supplies.
--
-- Correct answer, ordered: 0|1, 1|1, 2|2, 3|4, 10|1.
CREATE TABLE Followers (user_id INT, follower_id INT, PRIMARY KEY (user_id, follower_id));

-- user 3: four followers, one of them (99) is never a user_id itself
INSERT INTO Followers VALUES (3, 99);
INSERT INTO Followers VALUES (3, 0);

-- the sample
INSERT INTO Followers VALUES (2, 0);
INSERT INTO Followers VALUES (0, 1);

-- user 10: one follower, largest id
INSERT INTO Followers VALUES (10, 3);

INSERT INTO Followers VALUES (3, 1);
INSERT INTO Followers VALUES (1, 0);
INSERT INTO Followers VALUES (2, 1);
INSERT INTO Followers VALUES (3, 2);
