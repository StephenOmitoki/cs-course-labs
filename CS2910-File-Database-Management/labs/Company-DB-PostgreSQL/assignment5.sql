--a.
--i. violates the referenctial integrity constraint
-- dept_locations.dnumber must reference a valid department.dnumber
insert into public.dept_locations(dnumber, dlocation)
values(9999, 'Houston');

--ii violates not null constraint
-- fname is NOT NULL - providing NULL violates this constraint
insert into public.employee(fname,lname,ssn,bdate,salary,super_ssn)
values(NULL, 'Smith', 100000001, '1990-01-01', 30000, 888665555);

--iii violates primary key (unique) constraint
-- composite PK of works_on is (essn,pno) , (123456789, 1) already exists
insert into public.works_on(essn, pno, hours)
values(123456789,1,99);

--iv violates semantic constraint(enum)
--'Alien' is not a valid gender_data_type enum values
insert into public.employee(fname,lname,ssn,bdate,salary,super_ssn,sex)
values('Test','Person',100000002,'1995-05-05',25000,888665555,'Alien');

--successful insert into department
insert into public.department(dname,dnumber,mgr_ssn,mgr_start_date)
values('Human Resources',2,888665555,'2024-01-15');

--successful insert into project(Headquarters =dnum=1)
insert into public.project(pname,pnumber,plocation,dnum)
values('Product A', 40, 'Houston', 1);

--b. successful insert into dept_locations
insert into public.dept_locations(dnumber, dlocation)
values(2,'Houston'),(4,'Bellaire'),(2,'Sugarland');

--c.i Target table: dependent
-- create a spouse dependent for every employee who earns more than $35000
nsert into public.dependent(essn,dependent_name,relationship)
select ssn,lname,'Spouse'
from public.employee
where salary > 35000;

--ii. Assign all employees in department5 to project 1 fro 10 hours, only if they're not already assigned to project 1
insert into works_on as w (essn, pno, hours)
select e.ssn,1,10
from employee as e
where e.dno = 5
and not exists( select 1 from works_on w 
where w.essn = e.ssn and w.pno = 1);

--iii Target Table: Project
-- Create a follow up project for each department that already controls more than 2 projects
insert into project as p(pname,pnumber,plocation,dnum)
select 'Follow up', 500 + d.dnumber, 'Houston',d.dnumber
from department as d
where (select count(*) from project as p where p.dnum = d.dnumber)> 2;

--d.
--create table employee_archive(like employee including all);
insert into employee_archive 
select * from employee as e 
where salary > (select avg(salary) from employee);

--f.
delete from project as p
where pnumber = 40;

--g.
delete from dept_locations where dnumber in(1,4);

--h
alter table employee
drop constraint fk_employee_department;

alter table employee
add constraint fk_employee_department
foreign key (dno) references department(dnumber) on delete cascade;

alter table project
drop constraint project_dnum_fkey;

alter table project
add constraint project_dnum_fkey
foreign key (dnum) references department(dnumber) on delete cascade;

alter table dependent 
drop constraint dependent_essn_fkey;

alter table dependent
add constraint dependent_essn_fkey
foreign key (essn) references employee(ssn) on delete cascade;

delete from department
where dnumber = 4;



--i
delete from employee
where ssn not in (select distinct w.essn from works_on as w);

--j
update employee
set salary = 35000, address ='840, Fondren, Houston, TX'
where ssn = '123456789';

--k
update employee
set salary = 90000, dno = 1, address = '100 Fondren, Houston, TX'
where ssn in ('123456789','333445555','666884444','453453453');

--l
update employee
set salary = salary *1.10
where dno = (select d.dnumber from department as d where d.dname like 'R%');'