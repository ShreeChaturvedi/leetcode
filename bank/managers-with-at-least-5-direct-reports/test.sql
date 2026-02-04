-- Fixture for managers-with-at-least-5-direct-reports. Ids 101-106 are the sample; everything
-- else is added to kill a wrong query that still passes the sample. Which block kills what:
--
--   101 John, 5 reports (102-106)   The sample's answer, and the boundary. Kills HAVING COUNT(*) > 5
--                                   and anything that reads "at least five" as "more than five".
--                                   Ron (106) sits in department B while John is in A, so a join
--                                   that also matches on department counts only 4 and loses John.
--   201 Kim,  4 reports (202-205)   One short. Kills HAVING COUNT(*) >= 4 and COUNT(*) > 3.
--   301 Raj,  6 reports (302-307)   Kills HAVING COUNT(*) = 5, which passes the sample exactly.
--   401 Sara, 3 reports (411-413)   Two DIFFERENT managers who share a name, 3 reports each.
--   402 Sara, 3 reports (421-423)   Neither qualifies, but GROUP BY m.name pools them into 6 and
--                                   wrongly emits Sara. This is why the grouping key is m.id.
--   NULL managerId: 101, 201, 301, 401, 402   Five employees with no manager, so
--                                   GROUP BY managerId HAVING COUNT(*) >= 5 produces a NULL group
--                                   that passes. A query built as
--                                     Employee e LEFT JOIN Employee m ON e.managerId = m.id
--                                     GROUP BY e.managerId HAVING COUNT(*) >= 5
--                                   emits a spurious NULL name row. The self-join never sees it.
--   Departments are deliberately mixed: Ron (106) and Ida (306) are the odd ones out. A join that
--   also matches on department counts 4 for John and 5 for Raj, so it returns Raj alone. The bug
--   shows up as a missing John, not as an empty result, which is what makes it survive review.
--
-- Correct answer: John (5) and Raj (6). Kim, both Saras, and every leaf employee are out.
CREATE TABLE Employee (id INT, name VARCHAR(255), department VARCHAR(255), managerId INT);

-- the sample: John has exactly 5 direct reports, one of them in another department
INSERT INTO Employee VALUES (101, 'John',  'A', NULL);
INSERT INTO Employee VALUES (102, 'Dan',   'A', 101);
INSERT INTO Employee VALUES (103, 'James', 'A', 101);
INSERT INTO Employee VALUES (104, 'Amy',   'A', 101);
INSERT INTO Employee VALUES (105, 'Anne',  'A', 101);
INSERT INTO Employee VALUES (106, 'Ron',   'B', 101);

-- exactly 4 direct reports: the just-below boundary
INSERT INTO Employee VALUES (201, 'Kim',   'C', NULL);
INSERT INTO Employee VALUES (202, 'Ana',   'C', 201);
INSERT INTO Employee VALUES (203, 'Bea',   'C', 201);
INSERT INTO Employee VALUES (204, 'Cid',   'C', 201);
INSERT INTO Employee VALUES (205, 'Dov',   'C', 201);

-- 6 direct reports: above the boundary
INSERT INTO Employee VALUES (301, 'Raj',   'D', NULL);
INSERT INTO Employee VALUES (302, 'Eve',   'D', 301);
INSERT INTO Employee VALUES (303, 'Fay',   'D', 301);
INSERT INTO Employee VALUES (304, 'Gil',   'D', 301);
INSERT INTO Employee VALUES (305, 'Hal',   'D', 301);
INSERT INTO Employee VALUES (306, 'Ida',   'B', 301);
INSERT INTO Employee VALUES (307, 'Jon',   'D', 301);

-- two distinct managers with the same name, 3 reports each: 3 + 3 must not become 6
INSERT INTO Employee VALUES (401, 'Sara',  'E', NULL);
INSERT INTO Employee VALUES (411, 'Kay',   'E', 401);
INSERT INTO Employee VALUES (412, 'Lee',   'E', 401);
INSERT INTO Employee VALUES (413, 'Moe',   'E', 401);
INSERT INTO Employee VALUES (402, 'Sara',  'F', NULL);
INSERT INTO Employee VALUES (421, 'Ned',   'F', 402);
INSERT INTO Employee VALUES (422, 'Oma',   'F', 402);
INSERT INTO Employee VALUES (423, 'Pia',   'F', 402);
