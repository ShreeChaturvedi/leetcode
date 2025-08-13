-- combine-two-tables | LC 175 | Easy | https://leetcode.com/problems/combine-two-tables/
-- Dialect: MySQL on LeetCode. Plain ANSI join, so SQLite runs it unchanged.
--
-- The whole problem is the word "regardless": every person must appear even with no address.
-- LEFT JOIN silently drops them, and it still passes the sample, which is why people get this
-- wrong. LEFT JOIN keeps the left side and fills city/state with NULL.
SELECT p.firstName, p.lastName, a.city, a.state
FROM Person p
LEFT JOIN Address a ON p.personId = a.personId;
