-- movie-rating | LC 1341 | Medium | https://leetcode.com/problems/movie-rating/
-- Dialect: MySQL on LeetCode. Written with CTEs + plain UNION ALL so SQLite runs it unchanged
-- (SQLite rejects the parenthesised `(SELECT ... LIMIT 1) UNION ALL (SELECT ... LIMIT 1)` form
-- that most published answers use; MySQL accepts both).
--
-- Two unrelated top-1 queries stapled together, and three things go wrong:
--   1. UNION, not UNION ALL, silently collapses the two rows into one whenever a user happens to
--      share a name with the winning movie title. Nothing in the schema forbids that.
--   2. The tie-break is per half and it is on a different column each time: count DESC then
--      name ASC, versus AVG(rating) DESC then title ASC. One shared ORDER BY cannot do both.
--   3. February 2020 filters the *ratings*, not the movies. Averaging a movie's whole history and
--      then filtering by date, or forgetting the filter, ranks the wrong movie.
-- The half-open date range beats BETWEEN/LIKE/MONTH()+YEAR(): index friendly and portable.
WITH top_user AS (
    SELECT u.name AS results
    FROM MovieRating mr
    JOIN Users u ON u.user_id = mr.user_id
    GROUP BY mr.user_id, u.name
    ORDER BY COUNT(*) DESC, u.name ASC
    LIMIT 1
), top_movie AS (
    SELECT m.title AS results
    FROM MovieRating mr
    JOIN Movies m ON m.movie_id = mr.movie_id
    WHERE mr.created_at >= '2020-02-01' AND mr.created_at < '2020-03-01'
    GROUP BY mr.movie_id, m.title
    ORDER BY AVG(mr.rating) DESC, m.title ASC
    LIMIT 1
)
SELECT results FROM top_user
UNION ALL
SELECT results FROM top_movie;
