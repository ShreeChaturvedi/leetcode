-- Fixture for not-boring-movies. Rows 1-5 are the sample; 6-9 are added to kill wrong queries
-- that still pass the sample. Which row kills what:
--   id 6  'Amazing' 9.5   even, not boring, and the HIGHEST rating in the table. Any query that
--                         drops the parity filter, or writes id % 2 = 0, returns it first.
--   id 7  'not boring at all' 7.5   odd, must be KEPT. Kills description NOT LIKE '%boring%'
--                         and description NOT IN ('boring') spelled as a substring match.
--   id 3  'boring' 6.2    odd and boring, must be dropped. Kills omitting the description filter.
--   id 8  'boring' 3.1    even AND boring, dropped by either filter alone. Guards against a query
--                         that gets the right rows for the wrong reason on this fixture.
--   id 9  'Thrilling' 6.4 odd, kept, lowest rating of the kept rows. With ids 1, 5, 7, 9 all in
--                         the output and ratings 8.9, 9.1, 7.5, 6.4, insertion order (1,5,7,9) and
--                         rating-desc order (5,1,7,9) differ, so a missing ORDER BY rating DESC
--                         fails, and so does ORDER BY rating ASC or ORDER BY id.
-- No two kept rows share a rating, so the required ordering is total and the test is not flaky.
CREATE TABLE Cinema (
    id INT PRIMARY KEY,
    movie VARCHAR(255),
    description VARCHAR(255),
    rating FLOAT
);
INSERT INTO Cinema VALUES
    (1, 'War',         'great 3D',          8.9),
    (2, 'Science',     'fiction',           8.5),
    (3, 'irish',       'boring',            6.2),
    (4, 'Ice song',    'Fantacy',           8.6),
    (5, 'House card',  'Interesting',       9.1),
    (6, 'Blockbuster', 'Amazing',           9.5),
    (7, 'Cult hit',    'not boring at all', 7.5),
    (8, 'Snoozer',     'boring',            3.1),
    (9, 'Zebra',       'Thrilling',         6.4);
