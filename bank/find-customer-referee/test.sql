-- Fixture for find-customer-referee. Rows 1-6 are the sample from the statement; the rest kill
-- queries that still pass the sample. What kills what:
--
--   referee_id NULL (Will, Jane, Bill, Nina, Omar)   The point of the problem. A bare
--                     `WHERE referee_id != 2` returns only Zack, Pia and Quinn, because NULL != 2
--                     is NULL and WHERE drops it. Five of the eight expected names are NULL rows,
--                     so the wrong query fails loudly instead of by one row.
--
--   Jane, id 2, referee_id NULL   The referrer with id 2 is herself in the output. The filter is on
--                     who referred you, not on your own id, and `WHERE id != 2` passes the parts of
--                     the sample that matter until you look at Jane. Kept from the sample for that.
--
--   Pia referred by 12, Quinn referred by 20   Both must be kept. Any string-flavoured filter
--                     (`referee_id NOT LIKE '%2%'`, or comparing against '2' in a way that leans on
--                     the text) drops them. Customers 12 and 20 exist so the referrals are real.
--
--   Rosa referred by 2   A third excluded row, added after the sample's Alex and Mark so that a
--                     query returning "everything" is not accidentally close to the answer.
CREATE TABLE Customer (
    id         INT,
    name       VARCHAR(25),
    referee_id INT
);

INSERT INTO Customer VALUES
    (1,  'Will',  NULL),
    (2,  'Jane',  NULL),   -- the referrer herself, must appear
    (3,  'Alex',  2),      -- excluded
    (4,  'Bill',  NULL),
    (5,  'Zack',  1),
    (6,  'Mark',  2),      -- excluded
    (12, 'Nina',  NULL),
    (20, 'Omar',  NULL),
    (7,  'Pia',   12),     -- referee 12 contains a '2': kills LIKE-based filters
    (8,  'Quinn', 20),     -- referee 20 starts with a '2': same
    (9,  'Rosa',  2);      -- excluded
