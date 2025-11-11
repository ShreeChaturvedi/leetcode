-- students-and-examinations | LC 1280 | Easy | https://leetcode.com/problems/students-and-examinations/
-- Dialect: MySQL on LeetCode. Plain ANSI CROSS JOIN and LEFT JOIN, so SQLite runs it unchanged.
--
-- The output has a row for every (student, subject) pair, including pairs that appear nowhere in
-- Examinations. No join against Examinations can invent those rows, so the driving table has to be
-- the CROSS JOIN of Students and Subjects: that is the full grid, and Examinations is only ever
-- attached to it with a LEFT JOIN.
--
-- Two traps. COUNT(*) counts the grid row itself and returns 1 for a student who never sat the
-- exam; count a column that comes from the right side (e.name student_id) so the NULL of an
-- unmatched LEFT JOIN counts as 0. And the join needs BOTH keys: matching on student_id alone
-- multiplies every subject by every exam that student ever took.
SELECT s.student_id,
       s.student_name,
       sub.subject_name,
       COUNT(e.student_id) AS attended_exams
FROM Students s
CROSS JOIN Subjects sub
LEFT JOIN Examinations e
       ON e.student_id = s.student_id
      AND e.subject_name = sub.subject_name
GROUP BY s.student_id, s.student_name, sub.subject_name
ORDER BY s.student_id, sub.subject_name;
