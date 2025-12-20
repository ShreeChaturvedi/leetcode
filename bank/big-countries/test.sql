CREATE TABLE World (
    name       VARCHAR(255),
    continent  VARCHAR(255),
    area       INT,
    population INT,
    gdp        BIGINT
);

-- Rows from the problem statement. Afghanistan and Algeria qualify on population only;
-- Albania, Andorra and Angola qualify on neither.
INSERT INTO World VALUES ('Afghanistan', 'Asia',   652230,  25500100, 20343000000);
INSERT INTO World VALUES ('Albania',     'Europe', 28748,   2831741,  12960000000);
INSERT INTO World VALUES ('Algeria',     'Africa', 2381741, 37100000, 188681000000);
INSERT INTO World VALUES ('Andorra',     'Europe', 468,     78115,    3712000000);
INSERT INTO World VALUES ('Angola',      'Africa', 1246700, 20609294, 100990000000);

-- Added: qualifies on area only (population well under 25 million). An AND query, or a
-- population-only query, drops this row.
INSERT INTO World VALUES ('Australia',   'Oceania', 7692024, 23000000, 1300000000000);
-- Added: qualifies on both. Present in every wrong variant too, so it is the row that keeps
-- a broken query from returning nothing at all and looking obviously wrong.
INSERT INTO World VALUES ('Brazil',      'South America', 8515767, 205000000, 1800000000000);
-- Added: exactly on both thresholds. >= must include it; > drops it.
INSERT INTO World VALUES ('Edgeland',    'Asia',   3000000, 25000000, 1000000);
-- Added: one unit under both thresholds. >= must exclude it.
INSERT INTO World VALUES ('Nearland',    'Asia',   2999999, 24999999, 1000000);
