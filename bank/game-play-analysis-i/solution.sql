-- game-play-analysis-i | LC 511 | Easy | https://leetcode.com/problems/game-play-analysis-i/
-- Dialect: MySQL on LeetCode. Plain ANSI aggregate, so SQLite runs it unchanged.
--
-- MIN over the group, not "the first row you see". The primary key is (player_id, event_date),
-- so a player has many rows and nothing orders them; a bare `SELECT player_id, event_date ...
-- GROUP BY player_id` is accepted by MySQL with ONLY_FULL_GROUP_BY disabled and returns an
-- arbitrary row. Group by player_id alone: device_id varies within a player, so grouping by
-- (player_id, device_id) splits one player into several rows. The alias must be first_login.
SELECT player_id, MIN(event_date) AS first_login
FROM Activity
GROUP BY player_id;
