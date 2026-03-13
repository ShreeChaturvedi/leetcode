-- Fixture for customers-who-never-order. Customers 1-4 and the two orders are the sample; the rest
-- is added to kill queries that still pass the sample. What kills what:
--
--   Orders (5, NULL)   A NULL customerId. Under
--                        WHERE id NOT IN (SELECT customerId FROM Orders)
--                      the NULL makes the predicate UNKNOWN for every customer and the query returns
--                      an EMPTY result instead of Henry/Max/Zoe. The LEFT JOIN is unaffected: a NULL
--                      customerId equals nobody's id, so it matches no customer row.
--
--   Ada with 2 orders  Customer 6 (Ada) has two orders, so a naive inner-join-then-negate or a
--                      COUNT-based form has to handle multiplicity. Here Ada is simply absent from
--                      the answer, and no DISTINCT is required because every one of her joined rows
--                      is discarded.
--
--   Orders (6, 99)     An order whose customerId matches no customer at all. It must not remove
--                      anyone from the answer, and it must not add a row of its own: the LEFT JOIN
--                      drives off Customers, so an orphan order is simply never reached.
--
--   Zoe (id 7)         A second customer with no orders, so the answer is three names rather than
--                      the sample's two. A query that accidentally returns one row per Orders row
--                      cannot fake this.
--
-- Correct answer: Henry (2), Max (4), Zoe (7).
CREATE TABLE Customers (id INT, name VARCHAR(255));
CREATE TABLE Orders (id INT, customerId INT);

INSERT INTO Customers VALUES
    (1, 'Joe'),
    (2, 'Henry'),
    (3, 'Sam'),
    (4, 'Max'),
    (6, 'Ada'),
    (7, 'Zoe');

INSERT INTO Orders VALUES
    (1, 3),
    (2, 1),
    (3, 6),
    (4, 6),      -- Ada orders twice: multiplicity in the join
    (5, NULL),   -- nullable FK: breaks NOT IN, not the anti-join
    (6, 99);     -- order for a customer that does not exist
