CREATE TABLE Views (article_id INT, author_id INT, viewer_id INT, view_date DATE);
-- The fixture from the statement. The last two rows are an exact duplicate: without DISTINCT,
-- author 4 appears twice.
INSERT INTO Views VALUES
  (1, 3, 5, '2019-08-01'),
  (1, 3, 6, '2019-08-02'),
  (2, 7, 7, '2019-08-01'),
  (2, 7, 6, '2019-08-02'),
  (4, 7, 1, '2019-07-22'),
  (3, 4, 4, '2019-07-21'),
  (3, 4, 4, '2019-07-21');
-- Beyond the statement: author 2 views two different articles of their own (distinct rows, still
-- one output row), and author 9 is a pure viewer of someone else's article (must not appear).
INSERT INTO Views VALUES
  (5, 2, 2, '2019-07-01'),
  (6, 2, 2, '2019-07-02'),
  (7, 5, 9, '2019-07-03');
