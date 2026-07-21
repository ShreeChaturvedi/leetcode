-- Read the table back after solution.sql has run. verify.py diffs THIS against expected.txt when a
-- post.sql exists, which is how a DELETE/UPDATE problem gets checked: the statement itself returns
-- no rows, so without this an empty expected.txt would pass whatever the solution did.
SELECT id, email FROM Person ORDER BY id;
