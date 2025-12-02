CREATE TABLE Transactions (
    id INT,
    country VARCHAR(4),
    state VARCHAR(8),
    amount INT,
    trans_date DATE
);
-- The four rows from the statement.
INSERT INTO Transactions VALUES (121, 'US', 'approved', 1000, '2018-12-18');
INSERT INTO Transactions VALUES (122, 'US', 'declined', 2000, '2018-12-19');
INSERT INTO Transactions VALUES (123, 'US', 'approved', 2000, '2019-01-01');
INSERT INTO Transactions VALUES (124, 'DE', 'approved', 2000, '2019-01-07');
-- A group with NO approved row at all: approved_count must be 0 and approved_total_amount must be 0,
-- not NULL and not a missing row. This is what an inner-join-to-approved solution drops.
INSERT INTO Transactions VALUES (125, 'FR', 'declined', 500, '2019-02-03');
INSERT INTO Transactions VALUES (126, 'FR', 'declined', 700, '2019-02-28');
-- Same month number, different year: catches GROUP BY MONTH(trans_date).
INSERT INTO Transactions VALUES (127, 'US', 'approved', 300, '2019-12-31');
-- NULL country: SQL groups NULLs together, and the row must not vanish.
INSERT INTO Transactions VALUES (128, NULL, 'approved', 900, '2019-12-01');
