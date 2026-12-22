# CS2910 File and Database Management: live app

A Streamlit app that runs the SQL and file-record programs in this course folder. Every
database is built in memory with Python's built-in `sqlite3`, so no database server is
needed. The course files are read as they are and never changed.

## Tabs

- **Library queries (Lab 7)**: pick a query file and see the SQL and its result.
  Source: `labs/Lab7/query1.sql`, `query2.1.sql`, `query2.3.sql`, `query3.1.sql`,
  `query3.2.sql`, `query4.sql`. The lab's library database file is not in the repository,
  so the queries run on a small sample library (sample rows in `app.py`) with the same
  tables and columns.
- **Company constraints (Assignment 5)**: runs `labs/Company-DB-PostgreSQL/assignment5.sql`
  step by step on the COMPANY database from `labs/Company-DB-PostgreSQL/company.sql`. Each
  step shows the SQL, whether the database ran or refused it, and the table afterwards,
  plus a summary of the whole script. Sample rows are the COMPANY example from the Elmasri
  and Navathe textbook, which the assignment refers to.
- **Schema and SQL box**: tables, columns, keys and row counts for both databases, and a
  read-only box for your own `SELECT` or `WITH` query. Also shows `practice/create_tbls.sql`
  (the MySQL version of the COMPANY schema).
- **File records in C++ (Lab 1)**: compiles `labs/Lab1/Part2/main.cpp` with g++, runs it
  with menu choices you pick, and shows the output and the CSV files
  (`students.csv`, `courses.csv`, `grades.csv`) after the run.

Only the open tab runs. A link can open one tab directly with `?tab=` and one of
`queries`, `constraints`, `schema` or `records`, for example
`https://sql-databases.streamlit.app/?tab=records` for the C++ program.

## SQL changes made in memory for SQLite

company.sql (PostgreSQL):

- `COLLATE pg_catalog."default"`, `TABLESPACE pg_default`, the `OWNER to postgres` lines and
  the `public.` prefix are removed.
- `NOT DULL` is read as `NOT NULL`, and `> =` as `>=`.
- `DEFAULT nextval('department_dnumber_seq'::regclass)` is removed (SQLite has no sequences;
  every insert gives the department number).
- `"char"` becomes `CHAR(1)`.
- `gender_data_type` becomes `TEXT`, with triggers that refuse values other than `'M'` and
  `'F'` the way the PostgreSQL enum does.
- The foreign keys added with `ALTER TABLE ... ADD CONSTRAINT` are written into each
  `CREATE TABLE`, because SQLite cannot add constraints later. The one for `dept_location`
  is skipped: company.sql never creates that table, and its `IF EXISTS` skips it in
  PostgreSQL too.
- `dept_locations`, which the assignment uses, comes from `practice/create_tbls.sql`.

assignment5.sql:

- The stray `'` after the last semicolon is dropped.
- `nsert into` is read as `insert into` (part c.i).
- `dependent_name` is read as `dep_name`, the column name in company.sql (part c.i).
- `employee_archive` is created empty from `employee`, as in the commented-out line before
  part d.
- `ALTER TABLE ... DROP/ADD CONSTRAINT` (part h) is done by rebuilding the table with the
  new constraint and copying its rows. `fk_employee_department` and `dependent_essn_fkey`
  are matched to `employee_dno_fkey` and `dependent_emp_fkey`, their names in company.sql.

## Run locally

```
cd CS2910-File-Database-Management/app
python3 -m venv .venv
. .venv/bin/activate
pip install -r requirements.txt
streamlit run app.py
```

The Lab 1 tab needs `g++` on the PATH.
