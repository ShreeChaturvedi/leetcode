-- find-followers-count | LC 1729 | Easy | https://leetcode.com/problems/find-followers-count/
-- Dialect: MySQL on LeetCode. Plain GROUP BY, so SQLite runs it unchanged.
--
-- One table, one grouping. The whole problem is reading the direction of the edge: a row
-- (user_id, follower_id) means follower_id follows user_id, so "how many followers does a user
-- have" groups by user_id. Grouping by follower_id answers the opposite question (how many people
-- this person follows) and the sample already catches it.
--
-- Two graded details that are easy to drop:
--   * Column names. The judge compares headers, so it must be user_id and followers_count. The
--     alias is not cosmetic.
--   * ORDER BY user_id. The statement asks for ascending user_id, and MySQL's GROUP BY has given
--     no ordering guarantee since 5.7 dropped the implicit sort.
--
-- The universe of users is the user_id column, not every id that appears anywhere in the table.
-- Someone who only ever shows up as a follower_id gets no row at all, not a row with 0. There is
-- no Users table to outer-join against, so the honest reading is "each user that has followers".
--
-- COUNT(follower_id) and COUNT(*) are interchangeable here: (user_id, follower_id) is the primary
-- key, so follower_id is never NULL and no pair repeats. DISTINCT would be free but pointless.
SELECT user_id, COUNT(follower_id) AS followers_count
FROM Followers
GROUP BY user_id
ORDER BY user_id;
