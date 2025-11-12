CREATE TABLE Visits (visit_id INT, customer_id INT);
CREATE TABLE Transactions (transaction_id INT, visit_id INT, amount INT);

-- Fixture from the statement.
INSERT INTO Visits VALUES (1, 23), (2, 9), (4, 30), (5, 54), (6, 96), (7, 54), (8, 54);
INSERT INTO Transactions VALUES (2, 5, 310), (3, 5, 300), (9, 5, 200), (12, 1, 910), (13, 2, 970);

-- Rows the statement does not have, each one catching a specific wrong query:
--   customer 100 visits twice and transacts both times, so must not appear at all;
--   transaction 15 has amount 0, so "WHERE amount > 0" would wrongly resurrect visit 10;
--   transaction 16 has a NULL visit_id, which makes a NOT IN (...) solution return nothing.
INSERT INTO Visits VALUES (9, 100), (10, 100);
INSERT INTO Transactions VALUES (14, 9, 50), (15, 10, 0), (16, NULL, 77);
