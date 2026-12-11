-- SQLite
SELECT DISTINCT bk.title
FROM book bk
JOIN book_copies bc ON bk.book_id = bc.book_id
WHERE bc.branch_id IN (
    SELECT bc2.branch_id
    FROM book_copies bc2
    WHERE bc2.no_of_copies = (
        SELECT MAX(bc3.no_of_copies)
        FROM book_copies bc3
    )
);