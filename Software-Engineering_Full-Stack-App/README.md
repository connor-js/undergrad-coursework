# Software Engineering: Individual Full-Stack Assessment, Spring 2025

A small **university records app**: a React front end with CRUD forms for students, instructors and courses,
backed by a Flask REST API over MySQL.

```
Database Sql/   H2-Software.sql: creates UniversityDB (Instructor, Student, Course, …) with sample data
Web page/backend/   app.py: Flask + flask-mysqldb REST endpoints (GET/POST/PUT/DELETE per table), CORS for :3000
Web page/frontend/  React (create-react-app): App.js lists, adds, edits and deletes records with validation
```

## Run
```bash
mysql -u root -p < "Database Sql/H2-Software.sql"
cd "Web page/backend" && pip install flask flask-cors flask-mysqldb && MYSQL_PASSWORD=... python app.py
cd "Web page/frontend" && npm install && npm start      # http://localhost:3000
```

(`requirements.txt` / `environment.yml` are the original conda environment exports.)
