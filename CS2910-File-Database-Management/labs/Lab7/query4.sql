-- SQLite
SELECT br.name, br.phone, bk.title
FROM borrower br
LEFT JOIN book_loans bl ON br.card_no = bl.card_no
LEFT JOIN book bk ON bl.book_id = bk.book_id;