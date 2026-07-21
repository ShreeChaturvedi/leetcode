-- Fixture for delete-duplicate-emails. Rows beyond the statement's sample:
--   4/5/6 alice   three copies, so a "delete one duplicate per group" answer leaves 5 and 6 behind
--   10 carol      unique but with the largest id, so a "keep the smallest ids overall" answer drops it
--   7 dave, 9 dave  duplicate group whose survivor is NOT the group with the smallest id
CREATE TABLE Person (id INT PRIMARY KEY, email VARCHAR(255));
INSERT INTO Person VALUES
    (1,  'john@example.com'),
    (2,  'bob@example.com'),
    (3,  'john@example.com'),
    (4,  'alice@example.com'),
    (5,  'alice@example.com'),
    (6,  'alice@example.com'),
    (7,  'dave@example.com'),
    (9,  'dave@example.com'),
    (10, 'carol@example.com');
