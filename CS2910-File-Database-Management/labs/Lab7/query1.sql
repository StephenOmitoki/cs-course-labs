-- SQLite
SELECT bk.title, bc.no_of_copies
FROM book_copies bc
JOIN book bk ON bc.book_id = bk.book_id
WHERE bc.no_of_copies > (
    SELECT MAX(bc2.no_of_copies)
    FROM book_copies bc2
    WHERE bc2.branch_id = 1
);

