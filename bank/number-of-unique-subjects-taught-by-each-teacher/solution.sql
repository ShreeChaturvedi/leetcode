-- number-of-unique-subjects-taught-by-each-teacher | LC 2356 | Easy | https://leetcode.com/problems/number-of-unique-subjects-taught-by-each-teacher/
-- Dialect: MySQL on LeetCode. COUNT(DISTINCT col) is standard SQL, so SQLite runs it unchanged.
--
-- The primary key is (subject_id, dept_id), NOT (teacher_id, subject_id). So one teacher can have
-- several rows for the same subject, one per department, and COUNT(*) counts departments-taught,
-- not subjects-taught. DISTINCT inside the aggregate is the whole answer: teacher 1 has three rows
-- but two subjects.
--
-- The output column must be named cnt. LeetCode compares column names, so a missing alias fails
-- with a correct result set.
--
-- Note the shape: DISTINCT belongs inside COUNT, not on the SELECT. `SELECT DISTINCT teacher_id,
-- COUNT(subject_id)` dedupes the output rows after aggregation, which does nothing, because
-- GROUP BY has already made teacher_id unique.
SELECT teacher_id, COUNT(DISTINCT subject_id) AS cnt
FROM Teacher
GROUP BY teacher_id;
