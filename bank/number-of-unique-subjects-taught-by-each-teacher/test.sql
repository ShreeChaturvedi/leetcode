-- Fixture for number-of-unique-subjects-taught-by-each-teacher. Teachers 1 and 2 are the sample;
-- teachers 3 and 4 are added. What kills what:
--
--   Teacher 1 (from the sample)   Three rows, two distinct subjects. Already separates COUNT(*)
--                     from COUNT(DISTINCT subject_id), which is why the sample is worth keeping.
--
--   Teacher 4, subject 7 in departments 1, 2 and 3   The same separation pushed to its extreme:
--                     three rows, one subject, cnt = 1. COUNT(*) gives 3 and
--                     COUNT(subject_id) gives 3 as well, since COUNT(col) only skips NULLs.
--
--   Teacher 3, a single row   cnt = 1 for a teacher who genuinely teaches one subject. Paired with
--                     teacher 4 it means "cnt 1" is reachable two different ways, so a query that
--                     confuses rows with subjects cannot land on the right table by luck.
--
--   Teacher 2 (from the sample)   Four rows, four subjects, all in one department: the case where
--                     COUNT(*) happens to be right. Keeps a correct query honest about not
--                     over-deduping (e.g. GROUP BY teacher_id, dept_id would split nothing here but
--                     would split teacher 1).
--
-- Expected: 1 -> 2, 2 -> 4, 3 -> 1, 4 -> 1.
CREATE TABLE Teacher (
    teacher_id INT,
    subject_id INT,
    dept_id    INT
);

INSERT INTO Teacher VALUES
    (1, 2, 3),
    (1, 2, 4),   -- same subject, different dept: must not count twice
    (1, 3, 3),
    (2, 1, 1),
    (2, 2, 1),
    (2, 3, 1),
    (2, 4, 1),
    (3, 5, 1),   -- one row, one subject
    (4, 7, 1),
    (4, 7, 2),
    (4, 7, 3);   -- three rows, still one subject
