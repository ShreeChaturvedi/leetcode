CREATE TABLE Activity (
    machine_id    INT,
    process_id    INT,
    activity_type VARCHAR(8),   -- ENUM('start','end') on LeetCode
    timestamp     FLOAT
);
-- the fixture from the statement: 3 machines, 2 processes each
INSERT INTO Activity VALUES
    (0, 0, 'start', 0.712), (0, 0, 'end', 1.520),
    (0, 1, 'start', 3.140), (0, 1, 'end', 4.120),
    (1, 0, 'start', 0.550), (1, 0, 'end', 1.550),
    (1, 1, 'start', 0.430), (1, 1, 'end', 1.420),
    (2, 0, 'start', 4.100), (2, 0, 'end', 4.512),
    (2, 1, 'start', 2.500), (2, 1, 'end', 5.000);
-- machine 3: a single process that starts and ends at the same instant (start <= end allows it)
INSERT INTO Activity VALUES (3, 0, 'start', 5.000), (3, 0, 'end', 5.000);
-- machine 4: durations orders of magnitude apart, so a mean that is not near either one
INSERT INTO Activity VALUES
    (4, 0, 'start', 0.000), (4, 0, 'end', 10.000),
    (4, 1, 'start', 100.000), (4, 1, 'end', 100.002);
-- machine 5: 'end' rows inserted before their 'start' rows, and process ids that are not 0..k-1.
-- Nothing may depend on physical row order or on process_id being dense.
INSERT INTO Activity VALUES
    (5, 9, 'end', 8.000), (5, 4, 'end', 3.000),
    (5, 9, 'start', 6.000), (5, 4, 'start', 1.000);
