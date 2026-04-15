-- Fixture for invalid-tweets. Tweets 1 and 2 are the statement's sample (11 and 33 characters);
-- the rest is added to kill a query that still passes it. Every wrong query listed at the bottom
-- was run against THIS fixture and its result recorded. What kills what:
--
--   3  'Fifteen chars!!'   EXACTLY 15 characters, and therefore VALID: "strictly greater than 15".
--                     The sample cannot separate `> 15` from `>= 15`, since 11 and 33 sit far
--                     from the boundary. This row does: `>= 15` also returns tweets 3 and 9.
--
--   4  'Sixteen chars!!!'  EXACTLY 16, the first invalid length. Pins the boundary from the other
--                     side, so `> 16` or `>= 17` fails here.
--
--   5  'Fifteen chars!! '  16 characters, the 16th a TRAILING SPACE. Invalid. Any form that trims
--                     first (LENGTH(TRIM(content)), RTRIM, REPLACE of spaces) sees 15 and drops
--                     it. Also worth knowing: MySQL's VARCHAR keeps trailing spaces (CHAR would
--                     pad/strip them) and CHAR_LENGTH counts them.
--
--   6  '  Fifteen chars!!' 17 characters, two LEADING spaces, trimmed length 15. Invalid. Kills
--                     LTRIM and TRIM specifically, since only the left side is padded.
--
--   7  16 spaces          All-space content is legal (the charset includes ' ') and 16 characters
--                     is invalid. Under TRIM this is length 0, the loudest possible miss.
--
--   8  ''                 Empty content, length 0, valid. The degenerate low end; must not be
--                     returned and must not error.
--
--   9  '123456789012345'  15 alphanumeric characters, no spaces at all, valid. Separates the
--                     boundary test from anything space-related, and is a second victim of
--                     `>= 15`.
--
--   10 'a b c d e f g h i' 17 characters but only 9 non-space ones. Invalid. Kills the "count the
--                     real characters" idea, LENGTH(REPLACE(content, ' ', '')) > 15, which
--                     returns 9 and drops the row.
--
-- No multi-byte row: the statement guarantees content is alphanumeric, '!' or ' ', so the
-- LENGTH-versus-CHAR_LENGTH divergence cannot occur on judge input, and SQLite's LENGTH counts
-- characters anyway, so such a row would prove nothing here. See solution.sql.
--
-- Correct answer: 2, 4, 5, 6, 7, 10.
--
-- Wrong queries run against this fixture:
--   LENGTH(content) >= 15                     -> 2,3,4,5,6,7,9,10   (adds the two 15-char tweets)
--   LENGTH(content) > 16                      -> 2,6,10             (loses the two 16-char tweets)
--   LENGTH(TRIM(content)) > 15                -> 2,4,10             (loses 5, 6, 7)
--   LENGTH(REPLACE(content, ' ', '')) > 15    -> 2                  (loses 4, 5, 6, 7, 10)
--   SELECT content ... instead of tweet_id    -> right rows, wrong column
CREATE TABLE Tweets (tweet_id INT, content VARCHAR(255));

INSERT INTO Tweets VALUES
    (1,  'Let us Code'),                        -- sample, 11 chars, valid
    (2,  'More than fifteen chars are here!'),  -- sample, 33 chars, invalid
    (3,  'Fifteen chars!!'),                    -- 15, valid: strictly greater
    (4,  'Sixteen chars!!!'),                   -- 16, invalid: the first bad length
    (5,  'Fifteen chars!! '),                   -- 16 with a trailing space, invalid
    (6,  '  Fifteen chars!!'),                  -- 17 with two leading spaces, invalid
    (7,  '                '),                   -- 16 spaces, invalid
    (8,  ''),                                   -- empty, valid
    (9,  '123456789012345'),                    -- 15 alphanumeric, valid
    (10, 'a b c d e f g h i');                  -- 17 chars, 9 non-space, invalid
