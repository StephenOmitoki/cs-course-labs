"""
CS2910 File and Database Management - coursework explorer.

Runs the SQL and file-record programs from this course folder in the browser:
  - Lab 7 library queries (SQLite)
  - Assignment 5 on the COMPANY database (constraints, inserts, deletes, updates)
  - a schema browser with a read-only SQL box
  - the Lab 1 student records program in C++ (compiled with g++ and run with scripted input)

Every database is built in memory with Python's built-in sqlite3 module, so no
database server is needed. The course .sql and .cpp files are read from the
folders next to this app and are never changed. Run with:  streamlit run app.py
"""

import copy
import re
import shutil
import sqlite3
import subprocess
import tempfile
import time
from pathlib import Path

import pandas as pd
import streamlit as st


# =====================================================================
# PATHS TO THE COURSE FILES
# =====================================================================

COURSE_DIR = Path(__file__).resolve().parent.parent
LAB7_DIR = COURSE_DIR / "labs" / "Lab7"
COMPANY_DIR = COURSE_DIR / "labs" / "Company-DB-PostgreSQL"
LAB1_DIR = COURSE_DIR / "labs" / "Lab1" / "Part2"
PRACTICE_DIR = COURSE_DIR / "practice"

LAB7_FILES = [
    "query1.sql",
    "query2.1.sql",
    "query2.3.sql",
    "query3.1.sql",
    "query3.2.sql",
    "query4.sql",
]


def read_text(path):
    """Read one course file as text."""
    return Path(path).read_text(encoding="utf-8", errors="replace")


# =====================================================================
# SPLITTING A .SQL FILE INTO STATEMENTS
# =====================================================================

def split_sql(text):
    """Split SQL text on semicolons, ignoring semicolons inside quotes.

    Returns a list of {"comments": [...], "sql": "..."}. The "--" comment
    lines that come just before a statement are kept as its comments.
    """
    statements = []
    comments = []
    current = ""
    in_quote = False
    i = 0
    while i < len(text):
        ch = text[i]
        if in_quote:
            current += ch
            if ch == "'":
                in_quote = False
            i += 1
            continue
        if text.startswith("--", i):
            end = text.find("\n", i)
            if end == -1:
                end = len(text)
            if current.strip() == "":
                line = text[i + 2:end].strip()
                if line:
                    comments.append(line)
            else:
                current += text[i:end]
            i = end
            continue
        if ch == "'":
            in_quote = True
            current += ch
        elif ch == ";":
            if current.strip():
                statements.append({"comments": comments, "sql": current.strip()})
            comments = []
            current = ""
        else:
            current += ch
        i += 1
    if current.strip():
        statements.append({"comments": comments, "sql": current.strip()})
    return statements


# =====================================================================
# LAB 7: SAMPLE LIBRARY DATABASE
# The lab's own library database file is not in the repository, so the
# queries run against these sample rows. Table and column names match the
# ones used in the query files.
# =====================================================================

LIBRARY_SAMPLE_SQL = """
CREATE TABLE publisher (
    name     VARCHAR(40) PRIMARY KEY,
    address  VARCHAR(60),
    phone    VARCHAR(15)
);

CREATE TABLE book (
    book_id         INTEGER PRIMARY KEY,
    title           VARCHAR(60) NOT NULL,
    publisher_name  VARCHAR(40) REFERENCES publisher (name)
);

CREATE TABLE book_authors (
    book_id      INTEGER REFERENCES book (book_id),
    author_name  VARCHAR(40),
    PRIMARY KEY (book_id, author_name)
);

CREATE TABLE library_branch (
    branch_id    INTEGER PRIMARY KEY,
    branch_name  VARCHAR(30) NOT NULL,
    address      VARCHAR(60)
);

CREATE TABLE book_copies (
    book_id       INTEGER REFERENCES book (book_id),
    branch_id     INTEGER REFERENCES library_branch (branch_id),
    no_of_copies  INTEGER NOT NULL CHECK (no_of_copies >= 0),
    PRIMARY KEY (book_id, branch_id)
);

CREATE TABLE borrower (
    card_no  INTEGER PRIMARY KEY,
    name     VARCHAR(40) NOT NULL,
    address  VARCHAR(60),
    phone    VARCHAR(15)
);

CREATE TABLE book_loans (
    book_id    INTEGER REFERENCES book (book_id),
    branch_id  INTEGER REFERENCES library_branch (branch_id),
    card_no    INTEGER REFERENCES borrower (card_no),
    date_out   DATE,
    due_date   DATE,
    PRIMARY KEY (book_id, branch_id, card_no)
);

INSERT INTO publisher VALUES
    ('Penguin Classics', '80 Strand, London', '020-7010-3000'),
    ('Vintage', '1745 Broadway, New York', '212-782-9000'),
    ('Oxford World''s Classics', 'Great Clarendon St, Oxford', '01865-556767');

INSERT INTO book VALUES
    (1, 'Pride and Prejudice', 'Penguin Classics'),
    (2, 'Moby Dick', 'Vintage'),
    (3, 'Dracula', 'Oxford World''s Classics'),
    (4, 'Frankenstein', 'Penguin Classics'),
    (5, 'Jane Eyre', 'Vintage'),
    (6, 'Little Women', 'Penguin Classics'),
    (7, 'Middlemarch', 'Oxford World''s Classics'),
    (8, 'War and Peace', 'Vintage');

INSERT INTO book_authors VALUES
    (1, 'Jane Austen'), (2, 'Herman Melville'), (3, 'Bram Stoker'),
    (4, 'Mary Shelley'), (5, 'Charlotte Bronte'), (6, 'Louisa May Alcott'),
    (7, 'George Eliot'), (8, 'Leo Tolstoy');

INSERT INTO library_branch VALUES
    (1, 'Sharpstown', '12 Main St'),
    (2, 'Central', '100 Library Ave'),
    (3, 'Downtown', '45 River Rd'),
    (4, 'Eastside', '9 Oak Cres');

INSERT INTO book_copies VALUES
    (1, 1, 2), (2, 1, 3), (3, 1, 5), (4, 1, 4),
    (1, 2, 60), (2, 2, 75), (5, 2, 40), (6, 2, 90), (7, 2, 55),
    (3, 3, 6), (5, 3, 3), (7, 3, 8), (8, 3, 2),
    (4, 4, 1), (8, 4, 7);

INSERT INTO borrower VALUES
    (101, 'Ada Brooks', '14 Elm St', '780-555-0101'),
    (102, 'Ben Carter', '22 Pine Ave', '780-555-0102'),
    (103, 'Chloe Diaz', '8 Birch Rd', '780-555-0103'),
    (104, 'Dev Patel', '31 Cedar Ln', '780-555-0104');

INSERT INTO book_loans VALUES
    (1, 1, 101, '2026-01-05', '2026-01-19'),
    (6, 2, 101, '2026-01-07', '2026-01-21'),
    (3, 3, 102, '2026-01-10', '2026-01-24'),
    (8, 4, 103, '2026-01-12', '2026-01-26');
"""

# One plain-English line for each statement in each Lab 7 file.
LAB7_EXPLANATIONS = {
    "query1.sql": [
        "Which titles have more copies at some branch than the biggest stack "
        "of any single title at branch 1? (Subquery with MAX.)",
    ],
    "query2.1.sql": [
        "Same question as query1.sql (the two files hold the same query): titles "
        "stocked above branch 1's largest copy count.",
    ],
    "query2.3.sql": [
        "Which titles are held at the branch that has the single largest stack "
        "of copies? (Nested subqueries, three levels deep.)",
    ],
    "query3.1.sql": [
        "Which branches average more than 50 copies per title, and how many "
        "copies do they hold in total? (GROUP BY with HAVING AVG.)",
        "Average number of copies per title at each branch.",
    ],
    "query3.2.sql": [
        "For branches that hold more than 3 titles, how many of those titles "
        "have more than 5 copies? (Conditional SUM with CASE.)",
        "Branches that hold more than 3 titles, with the title count.",
        "Titles with more than 5 copies, counted for every branch.",
    ],
    "query4.sql": [
        "Every borrower with their phone number and any book they have out. "
        "LEFT JOIN keeps borrowers with no loans (their title is empty).",
    ],
}


def new_library_db():
    """Build a fresh in-memory library database with the sample rows."""
    conn = sqlite3.connect(":memory:", isolation_level=None)
    conn.execute("PRAGMA foreign_keys = ON")
    conn.executescript(LIBRARY_SAMPLE_SQL)
    return conn


# =====================================================================
# COMPANY DATABASE: company.sql TRANSLATED FOR SQLITE
# =====================================================================

# Sample rows from the COMPANY example in the Elmasri and Navathe database
# textbook (the employees, departments and projects that Assignment 5 refers
# to). Hours are whole numbers because company.sql declares
# works_on.hours as integer NOT NULL.
COMPANY_SAMPLE_ROWS = """
INSERT INTO department (dname, dnumber, mgr_ssn, mgr_start_date) VALUES
    ('Research', 5, 333445555, '1988-05-22'),
    ('Administration', 4, 987654321, '1995-01-01'),
    ('Headquarters', 1, 888665555, '1981-06-19');

INSERT INTO employee (fname, minit, lname, ssn, bdate, address, sex, salary, super_ssn, dno) VALUES
    ('John', 'B', 'Smith', 123456789, '1965-01-09', '731 Fondren, Houston, TX', 'M', 30000, 333445555, 5),
    ('Franklin', 'T', 'Wong', 333445555, '1955-12-08', '638 Voss, Houston, TX', 'M', 40000, 888665555, 5),
    ('Alicia', 'J', 'Zelaya', 999887777, '1968-01-19', '3321 Castle, Spring, TX', 'F', 25000, 987654321, 4),
    ('Jennifer', 'S', 'Wallace', 987654321, '1941-06-20', '291 Berry, Bellaire, TX', 'F', 43000, 888665555, 4),
    ('Ramesh', 'K', 'Narayan', 666884444, '1962-09-15', '975 Fire Oak, Humble, TX', 'M', 38000, 333445555, 5),
    ('Joyce', 'A', 'English', 453453453, '1972-07-31', '5631 Rice, Houston, TX', 'F', 25000, 333445555, 5),
    ('Ahmad', 'V', 'Jabbar', 987987987, '1969-03-29', '980 Dallas, Houston, TX', 'M', 25000, 987654321, 4),
    ('James', 'E', 'Borg', 888665555, '1937-11-10', '450 Stone, Houston, TX', 'M', 55000, NULL, 1);

INSERT INTO dept_locations (dnumber, dlocation) VALUES
    (1, 'Houston'), (4, 'Stafford'), (5, 'Bellaire'), (5, 'Sugarland'), (5, 'Houston');

INSERT INTO project (pname, pnumber, plocation, dnum) VALUES
    ('ProductX', 1, 'Bellaire', 5),
    ('ProductY', 2, 'Sugarland', 5),
    ('ProductZ', 3, 'Houston', 5),
    ('Computerization', 10, 'Stafford', 4),
    ('Reorganization', 20, 'Houston', 1),
    ('Newbenefits', 30, 'Stafford', 4);

INSERT INTO works_on (essn, pno, hours) VALUES
    (123456789, 1, 33), (123456789, 2, 8), (666884444, 3, 40),
    (453453453, 1, 20), (453453453, 2, 20), (333445555, 2, 10),
    (333445555, 3, 10), (333445555, 10, 10), (333445555, 20, 10),
    (999887777, 30, 30), (999887777, 10, 10), (987987987, 10, 35),
    (987987987, 30, 5), (987654321, 30, 20), (987654321, 20, 15),
    (888665555, 20, 0);

INSERT INTO dependent (essn, dep_name, sex, bdate, relationship) VALUES
    (333445555, 'Alice', 'F', '1986-04-05', 'Daughter'),
    (333445555, 'Theodore', 'M', '1983-10-25', 'Son'),
    (333445555, 'Joy', 'F', '1958-05-03', 'Spouse'),
    (987654321, 'Abner', 'M', '1942-02-28', 'Spouse'),
    (123456789, 'Michael', 'M', '1988-01-04', 'Son'),
    (123456789, 'Alice', 'F', '1988-12-30', 'Daughter'),
    (123456789, 'Elizabeth', 'F', '1967-05-05', 'Spouse');
"""

# Values allowed by the gender_data_type enum (emulated with triggers).
GENDER_VALUES = ("M", "F")

# Assignment 5 part h drops constraints by names that differ from the names
# in company.sql. These are matched to the company.sql constraint on the
# same column.
CONSTRAINT_NAME_MAP = {
    "fk_employee_department": "employee_dno_fkey",
    "dependent_essn_fkey": "dependent_emp_fkey",
}

FK_ALTER_PATTERN = re.compile(
    r"ALTER TABLE IF EXISTS public\.(\w+)\s+ADD CONSTRAINT (\w+)\s+"
    r"FOREIGN KEY \((\w+)\)\s+REFERENCES public\.(\w+) \((\w+)\);",
    re.IGNORECASE,
)


@st.cache_data
def company_schema():
    """Translate company.sql (PostgreSQL) into table definitions for SQLite.

    Returns {"tables": {name: {"body": ..., "fks": [...]}}, "skipped": [...]}.
    """
    text = read_text(COMPANY_DIR / "company.sql")

    # 1. Drop the "OWNER to postgres" lines (no users in SQLite).
    text = re.sub(r"ALTER TABLE IF EXISTS public\.\w+\s+OWNER to postgres;", "",
                  text, flags=re.IGNORECASE)

    # 2. Pull out the foreign keys. SQLite cannot add a constraint with
    #    ALTER TABLE, so they are written into each CREATE TABLE instead.
    fks = []
    for m in FK_ALTER_PATTERN.finditer(text):
        fks.append({"table": m.group(1).lower(), "name": m.group(2),
                    "col": m.group(3), "ref_table": m.group(4).lower(),
                    "ref_col": m.group(5), "cascade": False})
    text = FK_ALTER_PATTERN.sub("", text)

    # 3. Small PostgreSQL-to-SQLite changes inside the CREATE TABLE text.
    text = text.replace('COLLATE pg_catalog."default"', "")
    text = text.replace("TABLESPACE pg_default", "")
    text = text.replace("public.", "")
    text = text.replace("NOT DULL", "NOT NULL")
    text = re.sub(r"DEFAULT nextval\('\w+'::regclass\)", "", text)
    text = text.replace('"char"', "CHAR(1)")
    text = text.replace("gender_data_type", "TEXT")
    text = text.replace("> =", ">=")

    # 4. Read each CREATE TABLE body.
    tables = {}
    create_pattern = re.compile(r"CREATE TABLE IF NOT EXISTS (\w+)\s*\((.*?)\)\s*;",
                                re.IGNORECASE | re.DOTALL)
    for m in create_pattern.finditer(text):
        body = "\n".join(line.strip() for line in m.group(2).strip().splitlines()
                         if line.strip())
        tables[m.group(1).lower()] = {"body": body, "fks": []}

    # 5. dept_locations is used by Assignment 5 but not defined in
    #    company.sql, so its definition is taken from practice/create_tbls.sql.
    tbls_text = read_text(PRACTICE_DIR / "create_tbls.sql")
    m = re.search(r"create table DEPT_LOCATIONS\((.*?)\);", tbls_text,
                  re.IGNORECASE | re.DOTALL)
    if m:
        body = "\n".join(line.strip() for line in m.group(1).strip().splitlines()
                         if line.strip())
        tables["dept_locations"] = {"body": body, "fks": []}

    # 6. Attach the foreign keys to their tables.
    skipped = []
    for fk in fks:
        if fk["table"] in tables:
            tables[fk["table"]]["fks"].append(fk)
        else:
            skipped.append(fk["name"] + " (table " + fk["table"] + " is not defined)")

    return {"tables": tables, "skipped": skipped}


def make_create_sql(name, info, new_name=None):
    """Write the SQLite CREATE TABLE statement for one table."""
    lines = [line for line in info["body"].splitlines()]
    for fk in info["fks"]:
        clause = ("CONSTRAINT " + fk["name"] + " FOREIGN KEY (" + fk["col"] + ") "
                  "REFERENCES " + fk["ref_table"] + " (" + fk["ref_col"] + ")")
        if fk["cascade"]:
            clause += " ON DELETE CASCADE"
        lines[-1] = lines[-1] + ","
        lines.append(clause)
    body = "\n    ".join(lines)
    return "CREATE TABLE " + (new_name or name) + " (\n    " + body + "\n);"


def gender_trigger_sql(table):
    """Two triggers that reject sex values outside the enum, like PostgreSQL does."""
    allowed = ", ".join("'" + v + "'" for v in GENDER_VALUES)
    message = "invalid input value for enum gender_data_type"
    statements = []
    for event in ("INSERT", "UPDATE OF sex"):
        trigger_name = table + "_sex_enum_" + event.split()[0].lower()
        statements.append(
            "CREATE TRIGGER " + trigger_name + " BEFORE " + event + " ON " + table +
            " WHEN NEW.sex IS NOT NULL AND NEW.sex NOT IN (" + allowed + ")"
            " BEGIN SELECT RAISE(ABORT, '" + message + "'); END"
        )
    return statements


def company_setup_sql():
    """All the SQL used to build the starting COMPANY database, as one text."""
    schema = company_schema()
    parts = []
    for name, info in schema["tables"].items():
        parts.append(make_create_sql(name, info))
    for table in ("employee", "dependent"):
        for stmt in gender_trigger_sql(table):
            parts.append(stmt + ";")
    parts.append("CREATE TABLE employee_archive AS SELECT * FROM employee WHERE 0;")
    return "\n\n".join(parts)


def new_company_db():
    """Build a fresh in-memory COMPANY database with the sample rows.

    Returns {"conn": connection, "tables": table definitions} so that
    Assignment 5 part h can rebuild tables with new constraints.
    """
    schema = company_schema()
    tables = copy.deepcopy(schema["tables"])
    conn = sqlite3.connect(":memory:", isolation_level=None)
    conn.execute("PRAGMA foreign_keys = ON")
    for name, info in tables.items():
        conn.execute(make_create_sql(name, info))
    for table in ("employee", "dependent"):
        for stmt in gender_trigger_sql(table):
            conn.execute(stmt)
    # The script's commented line: create table employee_archive(like employee including all);
    conn.execute("CREATE TABLE employee_archive AS SELECT * FROM employee WHERE 0")
    # department and employee point at each other, so the foreign key
    # checks wait until the end of the load.
    conn.executescript("BEGIN; PRAGMA defer_foreign_keys = ON;" + COMPANY_SAMPLE_ROWS + "COMMIT;")
    return {"conn": conn, "tables": tables}


def rebuild_table(db, name):
    """Recreate one table with its current constraints, keeping its rows.

    This is the usual SQLite way to change constraints: create a new
    table, copy the rows, drop the old table and rename the new one.
    """
    conn = db["conn"]
    info = db["tables"][name]
    conn.execute("PRAGMA foreign_keys = OFF")
    conn.execute("BEGIN")
    try:
        conn.execute(make_create_sql(name, info, new_name=name + "_rebuild"))
        conn.execute("INSERT INTO " + name + "_rebuild SELECT * FROM " + name)
        conn.execute("DROP TABLE " + name)
        conn.execute("ALTER TABLE " + name + "_rebuild RENAME TO " + name)
        if name in ("employee", "dependent"):
            for stmt in gender_trigger_sql(name):
                conn.execute(stmt)
        conn.execute("COMMIT")
    except sqlite3.Error:
        conn.execute("ROLLBACK")
        raise
    finally:
        conn.execute("PRAGMA foreign_keys = ON")


DROP_PATTERN = re.compile(r"^alter table (\w+) drop constraint (\w+)$", re.IGNORECASE)
ADD_PATTERN = re.compile(
    r"^alter table (\w+) add constraint (\w+) foreign key \((\w+)\) "
    r"references (\w+) ?\((\w+)\)( on delete cascade)?$",
    re.IGNORECASE,
)


def run_company_statement(db, sql):
    """Run one Assignment 5 statement. Returns ("ok" or "rejected", message)."""
    conn = db["conn"]
    flat = " ".join(sql.split())
    try:
        # ALTER TABLE ... DROP CONSTRAINT (emulated: SQLite has no such command)
        m = DROP_PATTERN.match(flat)
        if m:
            table = m.group(1).lower()
            name = m.group(2)
            fks = db["tables"][table]["fks"]
            match = [fk for fk in fks if fk["name"] == name]
            if not match and name in CONSTRAINT_NAME_MAP:
                match = [fk for fk in fks if fk["name"] == CONSTRAINT_NAME_MAP[name]]
            if not match:
                raise sqlite3.OperationalError(
                    'constraint "' + name + '" of relation "' + table + '" does not exist')
            fks.remove(match[0])
            rebuild_table(db, table)
            return "ok", "Constraint " + match[0]["name"] + " dropped from " + table + "."

        # ALTER TABLE ... ADD CONSTRAINT ... FOREIGN KEY (emulated)
        m = ADD_PATTERN.match(flat)
        if m:
            table = m.group(1).lower()
            fks = db["tables"][table]["fks"]
            if any(fk["name"] == m.group(2) for fk in fks):
                raise sqlite3.OperationalError(
                    'constraint "' + m.group(2) + '" for relation "' + table + '" already exists')
            fks.append({"table": table, "name": m.group(2), "col": m.group(3),
                        "ref_table": m.group(4).lower(), "ref_col": m.group(5),
                        "cascade": m.group(6) is not None})
            rebuild_table(db, table)
            extra = " with ON DELETE CASCADE" if m.group(6) else ""
            return "ok", "Constraint " + m.group(2) + " added to " + table + extra + "."

        # Everything else runs as normal SQL.
        cur = conn.execute(sql)
        return "ok", str(cur.rowcount) + " row(s) affected."
    except sqlite3.Error as error:
        return "rejected", str(error)


# =====================================================================
# ASSIGNMENT 5: STATEMENTS AND WHAT EACH ONE DOES
# =====================================================================

def translate_assignment_statement(sql):
    """Apply the small in-memory changes SQLite needs. Returns (sql, notes)."""
    notes = []
    new_sql = sql
    if "public." in new_sql:
        new_sql = new_sql.replace("public.", "")
        notes.append("schema prefix public. removed")
    if re.match(r"^nsert\b", new_sql):
        new_sql = "i" + new_sql
        notes.append("typo nsert fixed to insert")
    if "dependent_name" in new_sql:
        new_sql = new_sql.replace("dependent_name", "dep_name")
        notes.append("column dependent_name is called dep_name in company.sql")
    flat = " ".join(new_sql.split()).lower()
    if flat.startswith("alter table"):
        notes.append("SQLite has no ALTER TABLE ... CONSTRAINT, so the app rebuilds the table with the new constraint")
    for old, new in CONSTRAINT_NAME_MAP.items():
        if re.search(r"drop constraint " + old + r"\b", flat):
            notes.append("constraint " + old + " is named " + new + " in company.sql")
    return new_sql, notes


# One entry per statement in assignment5.sql, in order:
# (label, plain-English line, expected outcome)
ASSIGNMENT5_STEPS = [
    ("a.i", "Insert a location for department 9999, which does not exist. "
            "Tests the foreign key from dept_locations to department.", "rejected"),
    ("a.ii", "Insert an employee with no first name. Tests NOT NULL.", "rejected"),
    ("a.iii", "Insert works_on (123456789, 1) a second time. Tests the composite primary key.", "rejected"),
    ("a.iv", "Insert an employee whose sex is 'Alien'. Tests the gender_data_type enum.", "rejected"),
    ("a (ok 1)", "Add the Human Resources department (number 2), managed by James Borg.", "ok"),
    ("a (ok 2)", "Add project Product A (number 40) to Headquarters.", "ok"),
    ("b", "Add three department locations in one INSERT.", "ok"),
    ("c.i", "INSERT ... SELECT: add a spouse dependent for every employee earning over $35,000.", "ok"),
    ("c.ii", "INSERT ... SELECT with NOT EXISTS: put every department 5 employee on project 1 "
             "for 10 hours, skipping anyone already on it.", "ok"),
    ("c.iii", "INSERT ... SELECT with a correlated COUNT: add a Follow up project for each "
              "department that controls more than 2 projects.", "ok"),
    ("d", "Copy employees paid above the average salary into employee_archive.", "ok"),
    ("f", "Delete project 40 (Product A).", "ok"),
    ("g", "Delete the locations of departments 1 and 4.", "ok"),
    ("h.1", "Drop the employee to department foreign key.", "ok"),
    ("h.2", "Add it back with ON DELETE CASCADE.", "ok"),
    ("h.3", "Drop the project to department foreign key.", "ok"),
    ("h.4", "Add it back with ON DELETE CASCADE.", "ok"),
    ("h.5", "Drop the dependent to employee foreign key.", "ok"),
    ("h.6", "Add it back with ON DELETE CASCADE.", "ok"),
    ("h.7", "Delete department 4. The cascades would remove its employees and projects, but "
            "works_on rows still point at them and that key has no cascade, so the database "
            "refuses the whole delete.", "rejected"),
    ("i", "Delete every employee who is not on any project (nobody matches in this data).", "ok"),
    ("j", "Change John Smith's salary and address.", "ok"),
    ("k", "Move four employees to department 1 with a $90,000 salary and a new address.", "ok"),
    ("l", "Give a 10% raise to the department whose name starts with R (Research). "
          "Step k already moved all four Research employees to department 1, so no rows "
          "change.", "ok"),
]


@st.cache_data
def assignment5_statements():
    """Read assignment5.sql and split it into statements.

    The file ends with a stray quote after the last semicolon; it is
    dropped before splitting so the last statement is not swallowed.
    """
    text = read_text(COMPANY_DIR / "assignment5.sql").rstrip()
    if text.endswith(";'"):
        text = text[:-1]
    statements = split_sql(text)
    for stmt in statements:
        stmt["run_sql"], stmt["notes"] = translate_assignment_statement(stmt["sql"])
    return statements


def run_assignment5(upto=None):
    """Run assignment5.sql on a fresh COMPANY database, step by step.

    Returns (results, db). results has one dict per statement that ran.
    """
    db = new_company_db()
    results = []
    statements = assignment5_statements()
    last = len(statements) - 1 if upto is None else upto
    for index, stmt in enumerate(statements[:last + 1]):
        status, message = run_company_statement(db, stmt["run_sql"])
        results.append({"index": index, "status": status, "message": message})
    return results, db


def target_table(sql):
    """Name of the table an INSERT, UPDATE, DELETE or ALTER works on."""
    m = re.search(r"(?:insert into|delete from|update|alter table)\s+(\w+)",
                  " ".join(sql.split()), re.IGNORECASE)
    return m.group(1).lower() if m else None


# =====================================================================
# READ-ONLY QUERIES AND SCHEMA
# =====================================================================

def first_keyword(sql):
    """First word of a statement after leading comments."""
    text = sql.strip()
    while True:
        if text.startswith("--"):
            newline = text.find("\n")
            text = "" if newline == -1 else text[newline + 1:].strip()
        elif text.startswith("/*"):
            end = text.find("*/")
            text = "" if end == -1 else text[end + 2:].strip()
        else:
            break
    words = text.split(None, 1)
    return words[0].lower().rstrip("(") if words else ""


def run_read_only(conn, sql, max_rows=1000, seconds=5):
    """Run one SELECT or WITH query. Anything that would change data is refused.

    Returns (DataFrame, truncated flag).
    """
    if first_keyword(sql) not in ("select", "with"):
        raise ValueError("Only SELECT or WITH queries can run here.")

    allowed = {sqlite3.SQLITE_SELECT, sqlite3.SQLITE_READ, sqlite3.SQLITE_FUNCTION,
               getattr(sqlite3, "SQLITE_RECURSIVE", 33)}

    def authorizer(action, arg1, arg2, db_name, source):
        return sqlite3.SQLITE_OK if action in allowed else sqlite3.SQLITE_DENY

    start = time.time()

    def too_slow():
        return 1 if time.time() - start > seconds else 0

    conn.execute("PRAGMA query_only = ON")
    conn.set_authorizer(authorizer)
    conn.set_progress_handler(too_slow, 10000)
    try:
        cur = conn.execute(sql)
        columns = [d[0] for d in cur.description] if cur.description else []
        rows = cur.fetchmany(max_rows + 1)
    finally:
        conn.set_authorizer(None)
        conn.set_progress_handler(None, 0)
    truncated = len(rows) > max_rows
    return pd.DataFrame(rows[:max_rows], columns=columns), truncated


def table_frame(conn, table):
    """All rows of one table as a DataFrame."""
    cur = conn.execute('SELECT * FROM "' + table + '"')
    return pd.DataFrame(cur.fetchall(), columns=[d[0] for d in cur.description])


def schema_overview(conn):
    """List of (table, row count, columns DataFrame) for every table."""
    overview = []
    names = [row[0] for row in conn.execute(
        "SELECT name FROM sqlite_master WHERE type = 'table' ORDER BY name")]
    for name in names:
        count = conn.execute('SELECT COUNT(*) FROM "' + name + '"').fetchone()[0]
        foreign = {}
        for fk in conn.execute('PRAGMA foreign_key_list("' + name + '")'):
            # fk = (id, seq, table, from, to, on_update, on_delete, match)
            text = fk[2] + "(" + fk[4] + ")"
            if fk[6] and fk[6] != "NO ACTION":
                text += " on delete " + fk[6].lower()
            foreign[fk[3]] = text
        rows = []
        for col in conn.execute('PRAGMA table_info("' + name + '")'):
            # col = (cid, name, type, notnull, default, pk)
            rows.append({
                "column": col[1],
                "type": col[2],
                "not null": "yes" if col[3] else "",
                "primary key": "yes" if col[5] else "",
                "references": foreign.get(col[1], ""),
            })
        overview.append((name, count, pd.DataFrame(rows)))
    return overview


# =====================================================================
# LAB 1: THE C++ STUDENT RECORDS PROGRAM
# =====================================================================

LAB1_DATA_FILES = ("students.csv", "courses.csv", "grades.csv")

# Menu number -> (label, list of inputs). Each input is (prompt, kind, default).
LAB1_MENU = {
    1: ("List all students (original order)", []),
    2: ("List students sorted A-Z", []),
    3: ("List students sorted Z-A", []),
    4: ("List all courses (original order)", []),
    5: ("List courses by semester", [("Semester", "text", "fall")]),
    6: ("List courses by semester sorted A-Z", [("Semester", "text", "fall")]),
    7: ("List courses by semester sorted Z-A", [("Semester", "text", "fall")]),
    8: ("Add new student", [("ID", "int", 3), ("Last name", "text", "Lee"),
                            ("First name", "text", "Sam"), ("Phone", "text", "7805550199"),
                            ("Email", "text", "s_lee@example.com")]),
    9: ("Add new course", [("Course code", "text", "CS3610"), ("Semester", "text", "fall"),
                           ("Course ID", "int", 5)]),
    10: ("Add grade for course", [("Student last name", "text", "Smith"),
                                  ("Course code", "text", "CS2910"), ("Grade", "float", 88.0)]),
    11: ("Update student info", [("Student ID", "int", 2),
                                 ("New phone (blank keeps current)", "text", "7805550123"),
                                 ("New email (blank keeps current)", "text", "")]),
    12: ("Search course by code", [("Course code", "text", "CS2020")]),
    13: ("Search student by last name", [("Last name", "text", "Smith")]),
    14: ("Search student by phone", [("Phone", "text", "4374567812")]),
    15: ("Calculate student average", [("Student last name", "text", "Smith")]),
    16: ("Calculate student average for term", [("Student last name", "text", "Smith"),
                                                ("Semester", "text", "winter")]),
    17: ("Calculate course average", [("Course code", "text", "CS2910")]),
}

LAB1_DEFAULT_STEPS = [
    {"choice": 1, "inputs": []},
    {"choice": 6, "inputs": ["fall"]},
    {"choice": 8, "inputs": ["3", "Lee", "Sam", "7805550199", "s_lee@example.com"]},
    {"choice": 2, "inputs": []},
    {"choice": 15, "inputs": ["Smith"]},
]


@st.cache_resource
def compile_lab1():
    """Compile labs/Lab1/Part2/main.cpp once. Returns (exe path or None, compiler messages)."""
    if shutil.which("g++") is None:
        return None, "g++ is not installed on this machine."
    build_dir = Path(tempfile.mkdtemp(prefix="cs2910_lab1_"))
    exe = build_dir / "lab1"
    result = subprocess.run(
        ["g++", "-std=c++17", "-O2", "-o", str(exe), str(LAB1_DIR / "main.cpp")],
        capture_output=True, text=True, timeout=180,
    )
    if result.returncode != 0:
        return None, result.stderr
    return str(exe), result.stderr


def step_label(step):
    """Short text for one menu step, e.g. '8. Add new student (3, Lee, ...)'."""
    label = str(step["choice"]) + ". " + LAB1_MENU[step["choice"]][0]
    if step["inputs"]:
        label += "  ->  " + " | ".join(value if value else "(blank)" for value in step["inputs"])
    return label


def run_lab1(exe, steps, seconds=5):
    """Run the compiled program in a temp folder with fresh copies of the CSV files.

    The menu choices and answers are sent on standard input, followed by 0
    (Exit). Returns (output text, files after the run, timed_out flag).
    """
    lines = []
    for step in steps:
        lines.append(str(step["choice"]))
        lines.extend(step["inputs"])
    lines.append("0")
    stdin_text = "\n".join(lines) + "\n"

    with tempfile.TemporaryDirectory(prefix="cs2910_run_") as work:
        for name in LAB1_DATA_FILES:
            shutil.copy(LAB1_DIR / name, Path(work) / name)
        timed_out = False
        try:
            result = subprocess.run([exe], input=stdin_text, capture_output=True,
                                    text=True, timeout=seconds, cwd=work)
            output = result.stdout
        except subprocess.TimeoutExpired as error:
            timed_out = True
            output = error.stdout or ""
            if isinstance(output, bytes):
                output = output.decode("utf-8", errors="replace")
        files_after = {name: read_text(Path(work) / name) for name in LAB1_DATA_FILES}
    if len(output) > 30000:
        output = output[:30000] + "\n... (output cut at 30,000 characters)"
    return output, files_after, timed_out


def clean_input(kind, value):
    """Turn a widget value into one line of program input."""
    if kind == "int":
        return str(int(value))
    if kind == "float":
        return ("%.2f" % float(value)).rstrip("0").rstrip(".")
    return str(value).replace("\n", " ").replace("\r", " ").strip()


# =====================================================================
# PAGE: LAB 7 LIBRARY QUERIES
# =====================================================================

def show_lab7_tab():
    st.subheader("Library queries (Lab 7)")
    st.write("Subqueries, GROUP BY with HAVING, conditional counts and outer joins, "
             "written for SQLite. Pick a query file to see the SQL and its result.")
    st.caption("The lab's own library database file is not in this repository, so the "
               "queries run against a small sample library with the same tables and columns "
               "(see the sample data below).")

    choice = st.selectbox("Query file", LAB7_FILES, key="lab7_file")
    text = read_text(LAB7_DIR / choice)
    st.code(text.strip(), language="sql")

    statements = split_sql(text)
    explanations = LAB7_EXPLANATIONS.get(choice, [])
    conn = new_library_db()
    for number, stmt in enumerate(statements):
        if len(statements) > 1:
            st.markdown("**Statement " + str(number + 1) + " of " + str(len(statements)) + "**")
        if number < len(explanations):
            st.write(explanations[number])
        try:
            frame, truncated = run_read_only(conn, stmt["sql"])
            st.dataframe(frame, hide_index=True)
            st.caption(str(len(frame)) + " row(s)" + (" (first 1,000 shown)" if truncated else ""))
        except (sqlite3.Error, ValueError) as error:
            st.error("Query failed: " + str(error))
    conn.close()

    with st.expander("Sample library data used here"):
        st.code(LIBRARY_SAMPLE_SQL.strip(), language="sql")


# =====================================================================
# PAGE: ASSIGNMENT 5 ON THE COMPANY DATABASE
# =====================================================================

def show_assignment5_tab():
    st.subheader("Constraints and data changes on the COMPANY database (Assignment 5)")
    st.write("assignment5.sql tests each kind of constraint with an INSERT that should be "
             "refused, then adds, copies, deletes and updates rows, and switches three "
             "foreign keys to ON DELETE CASCADE. The script runs in order on a fresh copy of "
             "the database; pick a step to see its SQL, what the database said, and the "
             "table afterwards.")

    statements = assignment5_statements()
    all_results, final_db = run_assignment5()
    final_db["conn"].close()

    summary = []
    for result in all_results:
        label = ASSIGNMENT5_STEPS[result["index"]][0] if result["index"] < len(ASSIGNMENT5_STEPS) else "?"
        summary.append({
            "step": label,
            "statement": " ".join(statements[result["index"]]["sql"].split())[:70],
            "outcome": "ran" if result["status"] == "ok" else "refused",
            "database says": result["message"],
        })

    options = list(range(len(statements)))

    def option_label(index):
        if index < len(ASSIGNMENT5_STEPS):
            return ASSIGNMENT5_STEPS[index][0] + " - " + ASSIGNMENT5_STEPS[index][1][:70]
        return "Statement " + str(index + 1)

    picked = st.selectbox("Step", options, format_func=option_label, key="a5_step")
    stmt = statements[picked]
    if picked < len(ASSIGNMENT5_STEPS):
        st.write(ASSIGNMENT5_STEPS[picked][1])
    if stmt["comments"]:
        st.caption("Comments in the file: " + " / ".join(stmt["comments"]))
    st.code(stmt["sql"], language="sql")
    if stmt["notes"]:
        st.caption("Run in SQLite as (" + "; ".join(stmt["notes"]) + "):")
        st.code(stmt["run_sql"], language="sql")

    results, db = run_assignment5(upto=picked)
    status, message = results[-1]["status"], results[-1]["message"]
    if status == "ok":
        st.success("Ran: " + message)
    else:
        st.warning("Refused by the database: " + message)

    table = target_table(stmt["run_sql"])
    if table:
        exists = db["conn"].execute(
            "SELECT COUNT(*) FROM sqlite_master WHERE type = 'table' AND name = ?",
            (table,)).fetchone()[0]
        if exists:
            st.markdown("**" + table + " after this step**")
            st.dataframe(table_frame(db["conn"], table), hide_index=True)
    db["conn"].close()

    st.markdown("**Whole script, step by step**")
    st.dataframe(pd.DataFrame(summary), hide_index=True)

    with st.expander("How the COMPANY database is built"):
        st.write("The schema comes from labs/Company-DB-PostgreSQL/company.sql, translated "
                 "for SQLite in memory (the file itself is not changed). The dept_locations "
                 "table comes from practice/create_tbls.sql. The rows are the COMPANY example "
                 "from the Elmasri and Navathe database textbook, which Assignment 5 refers to.")
        skipped = company_schema()["skipped"]
        if skipped:
            st.caption("Foreign key skipped (its ALTER uses IF EXISTS on a table that "
                       "company.sql never creates): " + ", ".join(skipped))
        st.markdown("Schema as run in SQLite")
        st.code(company_setup_sql(), language="sql")
        st.markdown("Sample rows")
        st.code(COMPANY_SAMPLE_ROWS.strip(), language="sql")
        st.markdown("company.sql as written (PostgreSQL)")
        st.code(read_text(COMPANY_DIR / "company.sql").strip(), language="sql")


# =====================================================================
# PAGE: SCHEMA BROWSER AND SQL BOX
# =====================================================================

def show_schema_tab():
    st.subheader("Schema browser and SQL box")
    which = st.radio("Database", ["Library (Lab 7)", "Company (starting rows)"],
                     horizontal=True, key="schema_db")

    if which.startswith("Library"):
        conn = new_library_db()
        example = ("SELECT lb.branch_name, COUNT(*) AS titles, SUM(bc.no_of_copies) AS copies\n"
                   "FROM library_branch lb\n"
                   "JOIN book_copies bc ON lb.branch_id = bc.branch_id\n"
                   "GROUP BY lb.branch_name\n"
                   "ORDER BY copies DESC;")
    else:
        conn = new_company_db()["conn"]
        example = ("SELECT d.dname, COUNT(e.ssn) AS employees, AVG(e.salary) AS avg_salary\n"
                   "FROM department d\n"
                   "LEFT JOIN employee e ON e.dno = d.dnumber\n"
                   "GROUP BY d.dname\n"
                   "ORDER BY avg_salary DESC;")

    for name, count, columns in schema_overview(conn):
        with st.expander(name + "  (" + str(count) + " rows)"):
            st.dataframe(columns, hide_index=True)
            if st.checkbox("Show rows", key="rows_" + which + "_" + name):
                st.dataframe(table_frame(conn, name), hide_index=True)
    conn.close()

    if not which.startswith("Library"):
        with st.expander("The same schema written for MySQL (practice/create_tbls.sql)"):
            st.code(read_text(PRACTICE_DIR / "create_tbls.sql").strip(), language="sql")

    st.markdown("**Try a query**")
    st.caption("Read-only: one SELECT or WITH statement per run, on a fresh copy of the "
               "database. Up to 1,000 rows are shown.")
    sql = st.text_area("SQL", value=example, height=160, key="free_sql_" + which)
    if st.button("Run query", key="run_free_sql"):
        conn = new_library_db() if which.startswith("Library") else new_company_db()["conn"]
        try:
            frame, truncated = run_read_only(conn, sql)
            st.dataframe(frame, hide_index=True)
            st.caption(str(len(frame)) + " row(s)" + (" (first 1,000 shown)" if truncated else ""))
        except ValueError as error:
            st.error(str(error))
        except sqlite3.Error as error:
            st.error("SQLite error: " + str(error))
        finally:
            conn.close()


# =====================================================================
# PAGE: LAB 1 C++ FILE RECORDS
# =====================================================================

def show_lab1_tab():
    st.subheader("Student records in plain files (Lab 1, C++)")
    st.write("A menu-driven C++ program that loads students, courses and grades from "
             "semicolon-separated files into vectors of structs, lists, sorts and searches "
             "them, works out averages, and writes changes back to the files. Build a list of "
             "menu choices, then run the compiled program; the answers are typed into it for "
             "you, and it exits with 0 at the end.")
    st.caption("The program reads grades.csv without a course code (it sets the code to an "
               "empty string), so the term and course averages only count a student's grades "
               "after option 10 has given that student a course code in the same run.")

    exe, messages = compile_lab1()
    if exe is None:
        st.error("The C++ program could not be compiled here.")
        st.code(messages or "", language="text")
        return

    if "lab1_steps" not in st.session_state:
        st.session_state["lab1_steps"] = copy.deepcopy(LAB1_DEFAULT_STEPS)

    choice = st.selectbox("Menu option", list(LAB1_MENU.keys()),
                          format_func=lambda n: str(n) + ". " + LAB1_MENU[n][0],
                          key="lab1_choice")
    values = []
    for index, (prompt, kind, default) in enumerate(LAB1_MENU[choice][1]):
        key = "lab1_in_" + str(choice) + "_" + str(index)
        if kind == "int":
            value = st.number_input(prompt, value=int(default), step=1, min_value=0,
                                    max_value=999999, key=key)
        elif kind == "float":
            value = st.number_input(prompt, value=float(default), step=1.0,
                                    min_value=0.0, max_value=100.0, key=key)
        else:
            value = st.text_input(prompt, value=default, max_chars=60, key=key)
        values.append(clean_input(kind, value))

    col_add, col_clear, col_reset = st.columns(3)
    if col_add.button("Add step", key="lab1_add"):
        if len(st.session_state["lab1_steps"]) < 30:
            st.session_state["lab1_steps"].append({"choice": choice, "inputs": values})
        else:
            st.warning("Up to 30 steps per run.")
    if col_clear.button("Clear steps", key="lab1_clear"):
        st.session_state["lab1_steps"] = []
    if col_reset.button("Reset to example", key="lab1_reset"):
        st.session_state["lab1_steps"] = copy.deepcopy(LAB1_DEFAULT_STEPS)

    steps = st.session_state["lab1_steps"]
    st.markdown("**Steps to run**")
    if steps:
        st.code("\n".join(step_label(step) for step in steps) + "\n0. Exit", language="text")
    else:
        st.caption("No steps yet. The program will only load the files and exit.")

    if st.button("Run program", type="primary", key="lab1_run"):
        output, files_after, timed_out = run_lab1(exe, steps)
        if timed_out:
            st.warning("The program did not finish within 5 seconds and was stopped.")
        st.markdown("**Program output**")
        st.code(output, language="text")
        st.markdown("**Data files after the run**")
        for name in LAB1_DATA_FILES:
            st.caption(name)
            st.code(files_after[name] or "(empty)", language="text")

    with st.expander("Starting data files (labs/Lab1/Part2)"):
        for name in LAB1_DATA_FILES:
            st.caption(name)
            st.code(read_text(LAB1_DIR / name), language="text")
    with st.expander("Source: labs/Lab1/Part2/main.cpp"):
        st.code(read_text(LAB1_DIR / "main.cpp"), language="cpp")


# =====================================================================
# MAIN PAGE
# =====================================================================

def main():
    st.set_page_config(page_title="CS2910 File and Database Management", layout="wide")
    st.title("CS2910 File and Database Management")
    st.write("SQL and file-record programs from my CS2910 coursework, running live. "
             "The databases are built in memory with SQLite each time a page loads, so "
             "nothing you run here changes anything.")

    tab_labels = {
        "queries": "Library queries (Lab 7)",
        "constraints": "Company constraints (Assignment 5)",
        "schema": "Schema and SQL box",
        "records": "File records in C++ (Lab 1)",
    }
    # A link can open one tab directly, e.g. ?tab=records for the C++ program.
    requested = st.query_params.get("tab", "")

    # on_change="rerun" makes the tabs lazy: only the open tab's code runs.
    tab_lab7, tab_a5, tab_schema, tab_lab1 = st.tabs(
        list(tab_labels.values()),
        default=tab_labels.get(requested),
        key="cs2910_tab",
        on_change="rerun",
    )
    with tab_lab7:
        if tab_lab7.open:
            show_lab7_tab()
    with tab_a5:
        if tab_a5.open:
            show_assignment5_tab()
    with tab_schema:
        if tab_schema.open:
            show_schema_tab()
    with tab_lab1:
        if tab_lab1.open:
            show_lab1_tab()


main()
