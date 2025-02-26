-- 1) Creates the database if it doesen't already exist
CREATE DATABASE IF NOT EXISTS UniversityDB;
USE UniversityDB;

-- 2) Creates the tables if they don't already exist

-- Table: Instructor
CREATE TABLE IF NOT EXISTS Instructor (
    InstructorID INT AUTO_INCREMENT PRIMARY KEY,
    Name VARCHAR(100) NOT NULL,
    Department VARCHAR(100)
) ENGINE = InnoDB;

-- Table: Student
CREATE TABLE IF NOT EXISTS Student (
    StudentID INT AUTO_INCREMENT PRIMARY KEY,
    StudentName VARCHAR(100) NOT NULL,
    CreditsEarned INT DEFAULT 0
) ENGINE = InnoDB;

-- Table: Course
CREATE TABLE IF NOT EXISTS Course (
    CourseID INT AUTO_INCREMENT PRIMARY KEY,
    CourseTitle VARCHAR(200) NOT NULL,
    InstructorID INT,
    CONSTRAINT fk_instructor
        FOREIGN KEY (InstructorID)
        REFERENCES Instructor(InstructorID)
        ON DELETE SET NULL
        ON UPDATE CASCADE
) ENGINE = InnoDB;

-- Table: Enrollment
CREATE TABLE IF NOT EXISTS Enrollment (
    EnrollmentID INT AUTO_INCREMENT PRIMARY KEY,
    StudentID INT NOT NULL,
    CourseID INT NOT NULL,
    Grade CHAR(2),
    CONSTRAINT fk_student
        FOREIGN KEY (StudentID)
        REFERENCES Student(StudentID)
        ON DELETE CASCADE
        ON UPDATE CASCADE,
    CONSTRAINT fk_course
        FOREIGN KEY (CourseID)
        REFERENCES Course(CourseID)
        ON DELETE CASCADE
        ON UPDATE CASCADE
) ENGINE = InnoDB;

-- 4) Inserting sample data to test

-- Instructors
INSERT INTO Instructor (Name, Department)
VALUES 
  ('Dr. Smith', 'Computer Science'),
  ('Dr. Johnson', 'Mathematics'),
  ('Dr. Kim', 'Psychology');

-- Students
INSERT INTO Student (StudentName, CreditsEarned)
VALUES
  ('Alice Anderson', 15),
  ('Bob Brown', 30),
  ('Charlie Clark', 60);

-- Courses
INSERT INTO Course (CourseTitle, InstructorID)
VALUES
  ('Intro to Programming', 1),
  ('Discrete Math', 2),
  ('Cognitive Science', 3);

-- Enrollments
INSERT INTO Enrollment (StudentID, CourseID, Grade)
VALUES
  (1, 1, 'A'),
  (1, 2, 'B'),
  (2, 1, 'C'),
  (2, 3, 'B'),
  (3, 2, 'A'),
  (3, 3, 'A');
