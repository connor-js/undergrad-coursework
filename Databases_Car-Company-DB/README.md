# Databases: Car Company Database (Final Project, team), Spring 2026

A database application for a car company with **Sales, Maintenance Services and Financial Services** divisions
(departments for new, used and online sales, service, loans and accounting).

## What's here
| File / folder | Description |
|---|---|
| `createDDL.sql` / `dropDDL.sql` | Schema: divisions, departments, roles, users, customers, vehicles, sales, services, loans, accounting |
| `loadAll.sql` | Sample data (fictional people, hashed passwords) |
| `OUR SCHEMA WE ARE GOING OFF.sql` | Design-phase schema |
| `project template/` | **Flask web app** with Jinja2 templates: login/registration, role-based dashboards, per-department pages (sales, vehicles, services, loans, accounting, reports) and admin pages for users, departments and divisions |
| `comprehensive_test.py` | End-to-end test suite that drives the app over HTTP with session cookies and checks all 11 requirements |
| `project-info.txt` | Project definition and requirements |

## Run
```bash
mysql -u root -p < createDDL.sql && mysql -u root -p < loadAll.sql
cd "project template" && pip install flask mysql-connector-python werkzeug requests && python app.py
python comprehensive_test.py
```
Database connection settings (localhost MySQL, database `CarCompanyDB`) are in `project template/utils.py`.
