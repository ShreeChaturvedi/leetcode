-- article-views-i | LC 1148 | Easy | https://leetcode.com/problems/article-views-i/
-- Dialect: MySQL on LeetCode. Plain ANSI, so SQLite runs it unchanged.
--
-- The table has no primary key and the statement says duplicate rows are allowed, so an author
-- who read their own article twice would come back twice. DISTINCT is the whole problem; the
-- sample fixture even ships the duplicate (article 3, author 4, viewer 4, twice) that catches it.
-- The output column is named `id`, not `author_id`, and must be sorted ascending.
SELECT DISTINCT author_id AS id
FROM Views
WHERE author_id = viewer_id
ORDER BY id;
