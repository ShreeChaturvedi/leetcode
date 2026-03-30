-- find-customer-referee | LC 584 | Easy | https://leetcode.com/problems/find-customer-referee/
-- Dialect: MySQL on LeetCode. Plain ANSI predicates, so SQLite runs it unchanged.
--
-- The entire problem is the second bullet, "not referred by any customer", and it exists because
-- `WHERE referee_id != 2` does NOT return those rows. NULL != 2 evaluates to NULL, not TRUE, and
-- WHERE keeps only TRUE. So the obvious one-liner returns Zack alone and silently drops every
-- customer with no referrer. `IS NULL` is the only way to test for NULL; `= NULL` is also NULL.
--
-- Equivalent forms that also work, for the record:
--   WHERE IFNULL(referee_id, 0) != 2        -- substitute a value that is not 2, then compare
--   WHERE NOT (referee_id = 2)              -- wrong: same NULL problem, NOT NULL is still NULL
-- The IFNULL form is shorter but hides the point; the explicit IS NULL says what is happening.
--
-- referee_id != 2 alone is also enough for referee_id = 22 or 12: this is an integer comparison, not
-- a string one. Anything written with LIKE ('%2%') breaks on those.
SELECT name
FROM Customer
WHERE referee_id IS NULL
   OR referee_id != 2;
