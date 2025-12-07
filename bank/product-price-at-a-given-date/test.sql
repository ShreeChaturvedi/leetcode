CREATE TABLE Products (product_id INT, new_price INT, change_date DATE);
-- rows 1..6 are the statement's example: product 3 only changes on 2019-08-18, so it must come
-- back at the default 10 rather than vanish.
INSERT INTO Products VALUES (1, 20, '2019-08-14'), (2, 50, '2019-08-14'), (1, 30, '2019-08-15'),
                            (1, 35, '2019-08-16'), (2, 65, '2019-08-17'), (3, 20, '2019-08-18');
-- product 4: a single change landing exactly on the target date, so <= must not be <.
INSERT INTO Products VALUES (4, 40, '2019-08-16');
-- product 5: every change is after the target, and there is more than one of them, so a query
-- that takes MAX(change_date) without filtering first would report 60 instead of 10.
INSERT INTO Products VALUES (5, 55, '2019-08-20'), (5, 60, '2019-08-25');
-- product 6: changes only before the target, one of them the day before the last, so the ranking
-- has to pick the latest and not the first or the largest price.
INSERT INTO Products VALUES (6, 99, '2019-08-01'), (6, 7, '2019-08-10');
