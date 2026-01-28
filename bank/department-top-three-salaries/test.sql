-- Fixture: the statement's example, plus two departments it does not have.
--   IT (1)    has one tie at the 2nd distinct salary. RANK and ROW_NUMBER both drop Will here.
--   Sales (2) has fewer than three employees, so "top three" must not require three rows.
--   Eng (3)   has a three-way tie at the *top* salary. DENSE_RANK keeps all six rows down to the
--             3rd distinct salary; RANK and ROW_NUMBER both stop after the three 100000s.
--   HR (4)    has no employees at all, so an inner join is required or it shows up with NULLs.
--   Ops (5)   has a tie straddling the 3rd distinct salary. DENSE_RANK and RANK both keep all
--             four rows; ROW_NUMBER keeps three and picks arbitrarily between Ivy and Jan. This
--             is the department that separates RANK from ROW_NUMBER, which IT and Eng do not.
CREATE TABLE Employee (id INT, name VARCHAR(255), salary INT, departmentId INT);
CREATE TABLE Department (id INT, name VARCHAR(255));

INSERT INTO Employee VALUES
    (1,  'Joe',   85000,  1),
    (2,  'Henry', 80000,  2),
    (3,  'Sam',   60000,  2),
    (4,  'Max',   90000,  1),
    (5,  'Janet', 69000,  1),
    (6,  'Randy', 85000,  1),
    (7,  'Will',  70000,  1),
    (8,  'Ann',   100000, 3),
    (9,  'Bob',   100000, 3),
    (10, 'Cid',   100000, 3),
    (11, 'Dee',   90000,  3),
    (12, 'Eve',   80000,  3),
    (13, 'Fay',   70000,  3),
    (14, 'Gus',   50000,  5),
    (15, 'Hal',   40000,  5),
    (16, 'Ivy',   30000,  5),
    (17, 'Jan',   30000,  5);

INSERT INTO Department VALUES (1, 'IT'), (2, 'Sales'), (3, 'Eng'), (4, 'HR'), (5, 'Ops');
