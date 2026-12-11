-- SQLite
SELECT lb.branch_name, SUM(bc.no_of_copies) AS total_copies
FROM library_branch lb
JOIN book_copies bc ON lb.branch_id = bc.branch_id
GROUP BY lb.branch_id, lb.branch_name
HAVING AVG(bc.no_of_copies) > 50;

SELECT lb.branch_id, lb.branch_name, AVG(bc.no_of_copies) AS avg_copies
FROM library_branch lb
JOIN book_copies bc ON lb.branch_id = bc.branch_id
GROUP BY lb.branch_id, lb.branch_name;