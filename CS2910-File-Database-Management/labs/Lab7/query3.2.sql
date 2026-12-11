-- SQLite
SELECT bc.branch_id,
       SUM(CASE WHEN bc.no_of_copies > 5 THEN 1 ELSE 0 END) AS books_over_5
FROM book_copies bc
GROUP BY bc.branch_id
HAVING COUNT(*) > 3;

SELECT branch_id, COUNT(*) AS book_count
FROM book_copies
GROUP BY branch_id
HAVING COUNT(*) > 3;

SELECT branch_id,
       SUM(CASE WHEN no_of_copies > 5 THEN 1 ELSE 0 END) AS books_over_5
FROM book_copies
GROUP BY branch_id;