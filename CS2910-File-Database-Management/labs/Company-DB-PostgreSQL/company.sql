-- Table: public.department

-- DROP TABLE IF EXISTS public.department;

CREATE TABLE IF NOT EXISTS public.department
(
	dname character varying(30) COLLATE pg_catalog."default" NOT NULL,
	dnumber integer NOT DULL DEFAULT nextval('department_dnumber_seq'::regclass),
	mgr_ssn integer,
	mgr_start_date date NOT NULL,
	CONSTRAINT department_pkey PRIMARY KEY (dnumber),
	CONSTRAINT department_dname_key UNIQUE (dname)
	
)

TABLESPACE pg_default;

ALTER TABLE IF EXISTS public.department
	OWNER to postgres;

-- Table: public.employee

-- DROP TABLE IF EXISTS public.employee;

CREATE TABLE IF NOT EXISTS public.employee
(
	fname character varying(25) COLLATE pg_catalog."default" NOT NULL,
	minit "char",
	lname character varying (25) COLLATE pg_catalog."default" NOT NULL,
	ssn integer NOT NULL,
	bdate date NOT NULL,
	address character varying(50) COLLATE pg_catalog."default",
	sex gender_data_type,
	salary integer NOT NULL CHECK (salary > 0),
	super_ssn integer,
	dno integer NOT NULL,
	CONSTRAINT employee_pkey PRIMARY KEY(ssn)
)

TABLESPACE pg_default;

ALTER TABLE IF EXISTS public.employee
	OWNER to postgres;

-- Table: public.project

-- DROP TABLE IF EXISTS public.project;

CREATE TABLE IF NOT EXISTS public.project
(
	pname character varying(40) COLLATE pg_catalog."default" NOT NULL,
	pnumber integer NOT NULL,
	plocation character varying(40) COLLATE pg_catalog."default",
	dnum integer NOT NULL,
	CONSTRAINT project_pkey PRIMARY KEY (pnumber)
)

TABLESPACE pg_default;

ALTER TABLE IF EXISTS public.project
	OWNER to postgres;

-- Table: public.works_on

-- DROP TABLE IF EXISTS public.works_on;

CREATE TABLE IF NOT EXISTS public.works_on
(
	essn integer NOT NULL,
	pno integer NOT NULL,
	hours integer NOT NULL CHECK (hours > = 0),
	CONSTRAINT works_on_pkey PRIMARY KEY (essn, pno)

)

TABLESPACE pg_default;

ALTER TABLE IF EXISTS public.works_on
	OWNER to postgres;

-- Table: public.dependent

-- DROP TABLE IF NOT EXISTS public.dependent;

CREATE TABLE IF NOT EXISTS public.dependent
(
	essn integer NOT NULL,
	dep_name character varying(40) COLLATE pg_catalog."default" NOT NULL,
	sex gender_data_type,
	bdate date,
	relationship character varying(20) COLLATE pg_catalog."default",
	CONSTRAINT dependent_pkey PRIMARY KEY (essn, dep_name)

)

TABLESPACE pg_default;

ALTER TABLE IF EXISTS public.dependent
	OWNER to postgres;

-- Foreign Keys

ALTER TABLE IF EXISTS public.employee
	ADD CONSTRAINT employee_dno_fkey
	FOREIGN KEY (dno)
	REFERENCES public.department (dnumber);
	
ALTER TABLE IF EXISTS public.employee
	ADD CONSTRAINT employee_super_fkey
	FOREIGN KEY (super_ssn)
	REFERENCES public.employee (ssn);

ALTER TABLE IF EXISTS public.department
	ADD CONSTRAINT department_mgr_fkey
	FOREIGN KEY (mgr_ssn)
	REFERENCES public.employee (ssn);
	
ALTER TABLE IF EXISTS public.dept_location
	ADD CONSTRAINT dept_location_fkey
	FOREIGN KEY (dnumber)
	REFERENCES public.department (dnumber);

ALTER TABLE IF EXISTS public.project
	ADD CONSTRAINT project_dnum_fkey
	FOREIGN KEY (dnum)
	REFERENCES public.department (dnumber);

ALTER TABLE IF EXISTS public.works_on
	ADD CONSTRAINT works_on_emp_fkey
	FOREIGN KEY (essn)
	REFERENCES public.employee (ssn);

ALTER TABLE IF EXISTS public.works_on
	ADD CONSTRAINT works_on_proj_fkey
	FOREIGN KEY (pno)
	REFERENCES public.project (pnumber);

ALTER TABLE IF EXISTS public.dependent
	ADD CONSTRAINT dependent_emp_fkey
	FOREIGN KEY (essn)
	REFERENCES public.employee (ssn);
			