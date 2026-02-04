-- managers-with-at-least-5-direct-reports | LC 570 | Medium | https://leetcode.com/problems/managers-with-at-least-5-direct-reports/
-- Dialect: MySQL on LeetCode. A plain self-join with GROUP BY / HAVING, so SQLite runs it unchanged.
--
-- The table is its own manager table: managerId points at another row's id. So join Employee to
-- itself, manager row against report row, count the reports per manager, keep the ones with 5+.
--
-- Why this shape and not the others:
--   * GROUP BY m.id, not m.name. Names are not unique here (only id is the primary key), so
--     grouping by name silently merges two different managers into one and can invent a manager
--     with 5 reports out of two who have 3 each. The fixture has exactly that pair.
--   * The join drops NULL managerId for free, because NULL = m.id is never true. The
--     GROUP BY managerId + LEFT JOIN back shape does not: employees with no manager form their own
--     group, and once five of them exist that group passes HAVING and emits a NULL name.
--   * HAVING COUNT(*) >= 5, not > 5 and not = 5. "At least five" includes exactly five, which is
--     the sample's own answer, and does not stop at five.
--   * Output is the manager's NAME, from the manager row, not the reports' managerId.
--
-- LeetCode's own hints push IN over JOIN and then warn that IN is slow. The IN form
--   SELECT name FROM Employee WHERE id IN
--     (SELECT managerId FROM Employee GROUP BY managerId HAVING COUNT(*) >= 5)
-- is also correct (id IN (NULL, 101) still matches only 101), just slower.
SELECT m.name
FROM Employee m
JOIN Employee e ON e.managerId = m.id
GROUP BY m.id, m.name
HAVING COUNT(*) >= 5;
