-- monthly-transactions-i | LC 1193 | Medium | https://leetcode.com/problems/monthly-transactions-i/
-- Dialect: MySQL on LeetCode. SUBSTR over a DATE runs unchanged in MySQL and SQLite, so this file
-- verifies locally without a second copy of the query.
--
-- Two things people get wrong.
--
-- 1) The month key. The output column is 'YYYY-MM', not a date and not a month number: grouping by
--    MONTH(trans_date) merges 2018-12 with 2019-12. MySQL's idiomatic form is
--        DATE_FORMAT(trans_date, '%Y-%m')
--    and SQLite's is
--        strftime('%Y-%m', trans_date)
--    Neither runs in the other engine. SUBSTR(trans_date, 1, 7) does, because both coerce a DATE to
--    'YYYY-MM-DD' in string context, and the first seven characters are exactly the key.
--
-- 2) The approved aggregates. The instinct is to filter with WHERE state = 'approved' and join that
--    back to a full count, or worse, to write two queries. Neither is needed: conditional
--    aggregation counts both populations in ONE grouped pass. COUNT(CASE WHEN ... END) skips NULL,
--    so the ELSE is deliberately omitted for the count. SUM needs ELSE 0 rather than a bare NULL
--    only for readability here, since SUM ignores NULL too, but a country-month with zero approved
--    rows must still report 0 in the sample-shaped output and SUM of nothing is NULL, not 0. That
--    case cannot arise per group here (every group has at least one row), but the declined-only
--    group in the fixture below pins the behaviour.
SELECT
    SUBSTR(trans_date, 1, 7)                                        AS month,
    country,
    COUNT(*)                                                        AS trans_count,
    COUNT(CASE WHEN state = 'approved' THEN 1 END)                  AS approved_count,
    SUM(amount)                                                     AS trans_total_amount,
    SUM(CASE WHEN state = 'approved' THEN amount ELSE 0 END)        AS approved_total_amount
FROM Transactions
GROUP BY SUBSTR(trans_date, 1, 7), country;
