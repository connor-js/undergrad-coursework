# backend/app.py
import os
from flask import Flask, jsonify, request
from flask_cors import CORS
from flask_mysqldb import MySQL

app = Flask(__name__)
CORS(app, resources={r"/*": {"origins": "http://localhost:3000"}})
app.config['MYSQL_HOST'] = 'localhost'
app.config['MYSQL_USER'] = 'root'
app.config['MYSQL_PASSWORD'] = os.environ.get('MYSQL_PASSWORD', '')
app.config['MYSQL_DB'] = 'UniversityDB'
mysql = MySQL(app)

# Students CRUD (unchanged)
@app.route('/students', methods=['GET', 'POST'])
@app.route('/students/<int:id>', methods=['PUT', 'DELETE'])
def students(id=None):
    cur = mysql.connection.cursor()
    if request.method == 'GET':
        cur.execute("SELECT * FROM Student")
        return jsonify([{'id': s[0], 'name': s[1], 'credits': s[2]} for s in cur.fetchall()])
    
    if request.method == 'POST':
        data = request.json
        cur.execute("INSERT INTO Student (StudentName, CreditsEarned) VALUES (%s, %s)", 
                   (data['name'], data['credits']))
        mysql.connection.commit()
        return jsonify({'message': 'Student added'})
    
    if request.method == 'PUT':
        data = request.json
        cur.execute("UPDATE Student SET StudentName=%s, CreditsEarned=%s WHERE StudentID=%s",
                   (data['name'], data['credits'], id))
        mysql.connection.commit()
        return jsonify({'message': 'Student updated'})
    
    if request.method == 'DELETE':
        cur.execute("DELETE FROM Student WHERE StudentID=%s", (id,))
        mysql.connection.commit()
        return jsonify({'message': 'Student deleted'})

# Courses CRUD (unchanged)
@app.route('/courses', methods=['GET', 'POST'])
@app.route('/courses/<int:id>', methods=['PUT', 'DELETE'])
def courses(id=None):
    cur = mysql.connection.cursor()
    if request.method == 'GET':
        cur.execute("""SELECT c.CourseID, c.CourseTitle, i.Name, c.InstructorID 
            FROM Course c LEFT JOIN Instructor i ON c.InstructorID = i.InstructorID""")
        return jsonify([{'id': c[0], 'title': c[1], 'instructor': c[2] or '', 'instructorId': c[3]} for c in cur.fetchall()])
    
    if request.method == 'POST':
        data = request.json
        cur.execute("INSERT INTO Course (CourseTitle, InstructorID) VALUES (%s, %s)",
                   (data['title'], data.get('instructorId')))
        mysql.connection.commit()
        return jsonify({'message': 'Course added'})
    
    if request.method == 'PUT':
        data = request.json
        cur.execute("UPDATE Course SET CourseTitle=%s, InstructorID=%s WHERE CourseID=%s",
                   (data['title'], data.get('instructorId'), id))
        mysql.connection.commit()
        return jsonify({'message': 'Course updated'})
    
    if request.method == 'DELETE':
        cur.execute("DELETE FROM Course WHERE CourseID=%s", (id,))
        mysql.connection.commit()
        return jsonify({'message': 'Course deleted'})

# Instructors CRUD (unchanged)
@app.route('/instructors', methods=['GET', 'POST'])
@app.route('/instructors/<int:id>', methods=['PUT', 'DELETE'])
def instructors(id=None):
    cur = mysql.connection.cursor()
    if request.method == 'GET':
        cur.execute("SELECT * FROM Instructor")
        return jsonify([{'id': i[0], 'name': i[1], 'department': i[2]} for i in cur.fetchall()])
    
    if request.method == 'POST':
        data = request.json
        cur.execute("INSERT INTO Instructor (Name, Department) VALUES (%s, %s)",
                   (data['name'], data['department']))
        mysql.connection.commit()
        return jsonify({'message': 'Instructor added'})
    
    if request.method == 'PUT':
        data = request.json
        cur.execute("UPDATE Instructor SET Name=%s, Department=%s WHERE InstructorID=%s",
                   (data['name'], data['department'], id))
        mysql.connection.commit()
        return jsonify({'message': 'Instructor updated'})
    
    if request.method == 'DELETE':
        cur.execute("DELETE FROM Instructor WHERE InstructorID=%s", (id,))
        mysql.connection.commit()
        return jsonify({'message': 'Instructor deleted'})

# Enrollment Management (updated with grades)
@app.route('/enrollments', methods=['GET', 'POST'])
@app.route('/enrollments/<int:id>', methods=['PUT', 'DELETE'])
def enrollments(id=None):
    cur = mysql.connection.cursor()
    if request.method == 'GET':
        cur.execute("""SELECT e.EnrollmentID, s.StudentName, c.CourseTitle, e.StudentID, e.CourseID, e.Grade 
            FROM Enrollment e
            JOIN Student s ON e.StudentID = s.StudentID
            JOIN Course c ON e.CourseID = c.CourseID""")
        return jsonify([{
            'id': e[0], 
            'student': e[1], 
            'course': e[2], 
            'studentId': e[3], 
            'courseId': e[4],
            'grade': e[5] or ''
        } for e in cur.fetchall()])
    
    if request.method == 'POST':
        data = request.json
        cur.execute("INSERT INTO Enrollment (StudentID, CourseID, Grade) VALUES (%s, %s, %s)",
                  (data['studentId'], data['courseId'], data.get('grade', '')))
        mysql.connection.commit()
        return jsonify({'message': 'Enrollment added'})
    
    if request.method == 'PUT':
        data = request.json
        cur.execute("UPDATE Enrollment SET StudentID=%s, CourseID=%s, Grade=%s WHERE EnrollmentID=%s",
                  (data['studentId'], data['courseId'], data.get('grade', ''), id))
        mysql.connection.commit()
        return jsonify({'message': 'Enrollment updated'})
    
    if request.method == 'DELETE':
        cur.execute("DELETE FROM Enrollment WHERE EnrollmentID=%s", (id,))
        mysql.connection.commit()
        return jsonify({'message': 'Enrollment removed'})

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000, debug=True)