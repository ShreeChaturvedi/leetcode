CREATE TABLE Movies (movie_id INT, title VARCHAR(30));
CREATE TABLE Users (user_id INT, name VARCHAR(30));
CREATE TABLE MovieRating (movie_id INT, user_id INT, rating INT, created_at DATE);

-- The statement's own fixture cannot tell a correct query from a lucky one: in both halves the
-- row that wins the tie-break is also the one the grouping scan reaches first, so dropping the
-- tie-break entirely still prints Daniel and Frozen 2. This fixture puts a decoy ahead of each
-- winner in id order (user 0 'Zoe', movie 0 'Zootopia') so the ORDER BY has to do real work.
INSERT INTO Movies VALUES
  (0, 'Zootopia'),   -- ties Frozen 2 at 4.0 in February, scanned first, title sorts last
  (1, 'Avengers'),   -- smallest title, but only 3.0, so it must lose on the average first
  (2, 'Frozen 2'),   -- the answer
  (3, 'Joker'),      -- also 4.0 in February
  (4, 'Aquaman');    -- no February ratings at all, avg 5.0 over all time
INSERT INTO Users VALUES
  (0, 'Zoe'),        -- ties Daniel at 3 movies, scanned first, name sorts last
  (1, 'Daniel'),     -- the answer
  (2, 'Monica'),
  (3, 'Maria'),
  (4, 'James'),
  (5, 'Aaron');      -- smallest name, only 2 movies, so it must lose on the count first

INSERT INTO MovieRating VALUES
  (0, 0, 4, '2020-02-05'),
  (0, 2, 4, '2020-02-06'),
  (1, 0, 4, '2020-02-11'),
  (1, 3, 2, '2020-02-12'),
  (1, 4, 1, '2020-01-01'),
  (1, 1, 3, '2020-01-12'),
  (2, 1, 5, '2020-02-17'),
  (2, 2, 2, '2020-02-01'),
  (2, 4, 5, '2020-02-29'),   -- 2020 is a leap year; cutting the range at 02-28 drops Frozen 2 to
  (2, 3, 2, '2020-03-01'),   -- 3.5 and hands half two to Joker
  (3, 1, 3, '2020-02-22'),
  (3, 2, 4, '2020-02-25'),
  (3, 5, 5, '2020-02-01'),   -- lower edge of the range
  (3, 3, 5, '2020-03-05'),
  (3, 0, 1, '2020-06-01'),
  (4, 5, 5, '2020-01-15');   -- Aquaman's only rating, outside February

-- Half one: Zoe, Daniel, Monica, Maria all rated 3 movies; James and Aaron rated 2. Answer Daniel.
-- Half two, February only: Zootopia 4.0, Avengers 3.0, Frozen 2 4.0, Joker 4.0, Aquaman no rows.
--                         Answer Frozen 2. Over all time Aquaman is 5.0 and wins, so a missing
--                         or misplaced date filter shows up immediately.
