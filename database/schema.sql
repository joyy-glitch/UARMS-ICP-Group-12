-- =============================================================
-- UARMS - University Academic Record Management System
-- CS313 group project - shared database schema + team rules
--
-- This file is the single source of truth for table and column
-- names. Do not rename anything without telling the whole group.
-- Read the TEAM RULES below before writing any code.
-- =============================================================
--
-- TEAM RULES
--
-- 1. WHO DOES WHAT (each person does their own classes, tables,
--    CRUD, UML part and write-ups)
--    Member 1 - People and access: Person, Student, Faculty,
--      AdminStaff, User, login, DBConnection. Also the database
--      diagram and the final backup script.
--      Write-ups: how admin captures student info; Security/User roles.
--    Member 2 - Academic structure: Department, Programme, Semester,
--      Course, Enrollment (course registration), main.cpp menu.
--      Write-ups: the Use Case diagram; how a student registers;
--      Data integrity.
--    Member 3 - Grades, fees, reports: Grade, Fee, Payment,
--      Transcript, GraduationReport (GPA + class of degree).
--      Write-ups: how faculty assign grades; how admin generates
--      transcripts; Scalability. Also puts the final report together.
--    Class diagram: one shared draw.io file, each draws own classes.
--
-- 2. TOOLS
--    - Console C++ app, Visual Studio 2022, C++17, build Release x64
--    - XAMPP (MariaDB). Start MySQL in the XAMPP Control Panel first.
--    - MySQL Connector/C++ 64-bit, SAME version for all of us,
--      installed to its default folder. Use the legacy JDBC API:
--      #include <mysql/jdbc.h>
--    - Visual Studio project settings (Release, x64):
--        C/C++ > Additional Include Directories:
--            <connector>\include\jdbc ; $(ProjectDir)
--        Linker > Additional Library Directories: <connector>\lib64\vs14
--        Linker > Input > Additional Dependencies: mysqlcppconn.lib
--        Copy the .dll files from <connector>\lib64 next to the .exe
--
-- 3. CONNECTION (same on every laptop)
--    host tcp://127.0.0.1:3306, database uarms,
--    user uarms_app, password Uarms#2026
--    First app login: username admin, password admin123
--
-- 4. FORMATS
--    - IDs are created by MySQL (AUTO_INCREMENT). Never type them in.
--    - Students, faculty and admin share one person_id from persons.
--    - Dates: 'YYYY-MM-DD', kept as std::string in C++
--    - Money: Ghana cedis, DECIMAL(10,2)
--    - Passwords: never stored as typed. Check login with
--      ... WHERE username = ? AND password_hash = SHA2(?, 256)
--
-- 5. CLASSES
--    - Person is an abstract base class with the persons columns:
--      personId, firstName, lastName, otherNames, gender,
--      dateOfBirth, nationality, phone, email, address.
--      It has virtual displayInfo() and pure virtual getRole().
--    - Student, Faculty, AdminStaff inherit from Person and add the
--      columns of their own table (in camelCase).
--    - Every table gets a data class (e.g. Course) and a manager
--      class (e.g. CourseManager) with these exact functions:
--          bool create(const Course& course);
--          bool readById(int id, Course& result);   // false if not found
--          std::vector<Course> readAll();
--          bool update(const Course& course);
--          bool remove(int id);
--    - Member 1 provides:
--          class DBConnection { public: static sql::Connection* get(); };
--          bool login(User& user);
--    - Menu functions that main.cpp calls after login:
--          peopleMenu(const User& user)     Member 1
--          academicsMenu(const User& user)  Member 2
--          recordsMenu(const User& user)    Member 3
--
-- 6. CODE STYLE
--    - Classes PascalCase, functions/variables camelCase,
--      constants UPPER_CASE, tables/columns snake_case
--    - One .h and one .cpp per class, same name as the class
--    - No "using namespace std;" in .h files
--    - One comment line above every class and public function
--    - Always prepared statements with ?, never add strings into SQL
--    - Wrap database calls in try/catch (sql::SQLException& e),
--      print e.what() and return false. Never let the app crash.
--    - Read text input with std::getline
--
-- 7. ROLES (each menu only shows what the role allows)
--    Admin:   all add/edit/delete, register students, transcripts,
--             graduating list, record payments
--    Faculty: own profile; view and grade students in own courses only
--    Student: own profile; register own courses; view own grades,
--             fees and transcript
--
-- 8. GRADES
--    GPA = sum(grade_point x credits) / sum(credits)
--    grade_scale and degree_classes are filled at the bottom of this
--    file. Values come from Scholaro's listing for Ashesi; check them
--    against the Ashesi Student Handbook before submitting.
--
-- 9. GITHUB (private repo uarms-cs313, Member 1 creates it)
--    UARMS/main.cpp          Member 2
--    UARMS/common/           Member 1 (DBConnection, Person, User)
--    UARMS/people/           Member 1
--    UARMS/academics/        Member 2
--    UARMS/records/          Member 3
--    database/schema.sql     this file (shared)
--    database/ test data, loaded after this file in this order:
--      sample_academics.sql     Member 2: departments, programmes, semesters
--      sample_people.sql        Member 1: students, faculty, admin, users
--      sample_registration.sql  Member 2: courses, enrollments
--      sample_records.sql       Member 3: grades, fees, payments
--    (courses need lecturers and enrollments need students, so Member 2's
--    data is split into two files)
--    docs/uml/, docs/report/
--    - Includes use the folder name: #include "common/DBConnection.h"
--    - Only edit your own folders. Pull before you push.
--    - Commit messages start with your member number: "M2: add course CRUD"
--
-- =============================================================
--
-- Works on XAMPP (MariaDB) and on MySQL 8.
-- XAMPP: open phpMyAdmin > SQL tab, paste this whole file, click Go.
-- It deletes and recreates the uarms database each time.
-- =============================================================

DROP DATABASE IF EXISTS uarms;
CREATE DATABASE uarms CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE uarms;

-- The C++ app always logs in with this account (same on every laptop).
-- Created for both 'localhost' and '127.0.0.1' so the connection works either way.
CREATE USER IF NOT EXISTS 'uarms_app'@'localhost' IDENTIFIED BY 'Uarms#2026';
CREATE USER IF NOT EXISTS 'uarms_app'@'127.0.0.1' IDENTIFIED BY 'Uarms#2026';
GRANT SELECT, INSERT, UPDATE, DELETE ON uarms.* TO 'uarms_app'@'localhost';
GRANT SELECT, INSERT, UPDATE, DELETE ON uarms.* TO 'uarms_app'@'127.0.0.1';

-- =============================================================
-- MEMBER 1: People and access
-- =============================================================

-- Base table for everyone (matches the Person base class)
CREATE TABLE persons (
    person_id      INT AUTO_INCREMENT PRIMARY KEY,
    first_name     VARCHAR(50)  NOT NULL,
    last_name      VARCHAR(50)  NOT NULL,
    other_names    VARCHAR(50),
    gender         ENUM('Male', 'Female') NOT NULL,
    date_of_birth  DATE         NOT NULL,
    nationality    VARCHAR(50)  NOT NULL,
    phone          VARCHAR(20)  NOT NULL,
    email          VARCHAR(100) NOT NULL UNIQUE,
    address        VARCHAR(200),
    created_at     DATETIME DEFAULT CURRENT_TIMESTAMP,
    INDEX idx_persons_name (last_name, first_name)
) ENGINE = InnoDB AUTO_INCREMENT = 10001;

-- =============================================================
-- MEMBER 2: Academic structure (created here because students
-- and faculty point to departments and programmes)
-- =============================================================

CREATE TABLE departments (
    department_id    INT AUTO_INCREMENT PRIMARY KEY,
    department_code  VARCHAR(10)  NOT NULL UNIQUE,
    department_name  VARCHAR(100) NOT NULL UNIQUE
) ENGINE = InnoDB;

CREATE TABLE programmes (
    programme_id      INT AUTO_INCREMENT PRIMARY KEY,
    department_id     INT          NOT NULL,
    programme_name    VARCHAR(100) NOT NULL UNIQUE,
    degree_type       VARCHAR(20)  NOT NULL,          -- e.g. BSc
    duration_years    INT          NOT NULL DEFAULT 4,
    required_credits  DECIMAL(5,1) NOT NULL,           -- credits needed to graduate
    FOREIGN KEY (department_id) REFERENCES departments(department_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE = InnoDB;

-- =============================================================
-- MEMBER 1 (continued): the three kinds of people
-- Each row shares its person_id with a row in persons.
-- =============================================================

CREATE TABLE students (
    person_id        INT PRIMARY KEY,
    programme_id     INT NOT NULL,
    admission_year   INT NOT NULL,
    previous_school  VARCHAR(100),
    guardian_name    VARCHAR(100),
    guardian_phone   VARCHAR(20),
    status           ENUM('Active', 'Graduated', 'Withdrawn', 'Suspended') NOT NULL DEFAULT 'Active',
    FOREIGN KEY (person_id) REFERENCES persons(person_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    FOREIGN KEY (programme_id) REFERENCES programmes(programme_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE = InnoDB;

CREATE TABLE faculty (
    person_id              INT PRIMARY KEY,
    department_id          INT NOT NULL,
    academic_rank          VARCHAR(50)  NOT NULL,      -- e.g. Lecturer
    highest_qualification  VARCHAR(100) NOT NULL,      -- e.g. PhD Computer Science
    specialization         VARCHAR(100),
    hire_date              DATE NOT NULL,
    FOREIGN KEY (person_id) REFERENCES persons(person_id)
        ON DELETE CASCADE ON UPDATE CASCADE,
    FOREIGN KEY (department_id) REFERENCES departments(department_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE = InnoDB;

CREATE TABLE admin_staff (
    person_id  INT PRIMARY KEY,
    job_title  VARCHAR(50) NOT NULL,                   -- e.g. Registrar
    office     VARCHAR(50),
    hire_date  DATE NOT NULL,
    FOREIGN KEY (person_id) REFERENCES persons(person_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE = InnoDB;

-- Login accounts. Passwords are stored as SHA2(password, 256).
CREATE TABLE users (
    user_id        INT AUTO_INCREMENT PRIMARY KEY,
    person_id      INT NOT NULL UNIQUE,
    username       VARCHAR(50) NOT NULL UNIQUE,
    password_hash  CHAR(64)    NOT NULL,
    role           ENUM('Admin', 'Faculty', 'Student') NOT NULL,
    is_active      TINYINT(1)  NOT NULL DEFAULT 1,
    FOREIGN KEY (person_id) REFERENCES persons(person_id)
        ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE = InnoDB;

-- =============================================================
-- MEMBER 2 (continued): semesters, courses, registration
-- =============================================================

CREATE TABLE semesters (
    semester_id    INT AUTO_INCREMENT PRIMARY KEY,
    semester_name  VARCHAR(20) NOT NULL,               -- e.g. Fall 2026
    academic_year  VARCHAR(9)  NOT NULL,               -- e.g. 2026/2027
    start_date     DATE NOT NULL,
    end_date       DATE NOT NULL,
    UNIQUE (semester_name)
) ENGINE = InnoDB;

CREATE TABLE courses (
    course_id      INT AUTO_INCREMENT PRIMARY KEY,
    course_code    VARCHAR(10)  NOT NULL UNIQUE,       -- e.g. CS313
    course_title   VARCHAR(100) NOT NULL,
    credits        DECIMAL(3,1) NOT NULL DEFAULT 1.0,
    department_id  INT NOT NULL,
    lecturer_id    INT,                                -- a faculty person_id
    FOREIGN KEY (department_id) REFERENCES departments(department_id)
        ON DELETE RESTRICT ON UPDATE CASCADE,
    FOREIGN KEY (lecturer_id) REFERENCES faculty(person_id)
        ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE = InnoDB;

-- A student taking a course in a semester (course registration)
CREATE TABLE enrollments (
    enrollment_id  INT AUTO_INCREMENT PRIMARY KEY,
    student_id     INT NOT NULL,
    course_id      INT NOT NULL,
    semester_id    INT NOT NULL,
    enrolled_on    DATETIME DEFAULT CURRENT_TIMESTAMP,
    UNIQUE (student_id, course_id, semester_id),       -- no double registration
    FOREIGN KEY (student_id) REFERENCES students(person_id)
        ON DELETE RESTRICT ON UPDATE CASCADE,
    FOREIGN KEY (course_id) REFERENCES courses(course_id)
        ON DELETE RESTRICT ON UPDATE CASCADE,          -- can't delete a course with students
    FOREIGN KEY (semester_id) REFERENCES semesters(semester_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE = InnoDB;

-- =============================================================
-- MEMBER 3: Grades, fees and reports
-- =============================================================

-- Grading scale (filled at the bottom of this file).
CREATE TABLE grade_scale (
    letter_grade  VARCHAR(2)   PRIMARY KEY,            -- e.g. A, B+
    min_score     DECIMAL(5,2) NOT NULL,
    max_score     DECIMAL(5,2) NOT NULL,
    grade_point   DECIMAL(3,2) NOT NULL
) ENGINE = InnoDB;

-- Class of degree bands (filled at the bottom of this file).
CREATE TABLE degree_classes (
    class_id    INT AUTO_INCREMENT PRIMARY KEY,
    class_name  VARCHAR(50)  NOT NULL UNIQUE,          -- e.g. First Class
    min_gpa     DECIMAL(3,2) NOT NULL,
    max_gpa     DECIMAL(3,2) NOT NULL
) ENGINE = InnoDB;

-- One grade per enrollment
CREATE TABLE grades (
    grade_id       INT AUTO_INCREMENT PRIMARY KEY,
    enrollment_id  INT NOT NULL UNIQUE,
    score          DECIMAL(5,2) NOT NULL CHECK (score BETWEEN 0 AND 100),
    letter_grade   VARCHAR(2)   NOT NULL,
    graded_by      INT,                                -- a faculty person_id
    graded_on      DATETIME DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (enrollment_id) REFERENCES enrollments(enrollment_id)
        ON DELETE RESTRICT ON UPDATE CASCADE,          -- can't drop a graded course
    FOREIGN KEY (letter_grade) REFERENCES grade_scale(letter_grade)
        ON DELETE RESTRICT ON UPDATE CASCADE,
    FOREIGN KEY (graded_by) REFERENCES faculty(person_id)
        ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE = InnoDB;

-- Fees billed to a student for a semester (amounts in GHS)
CREATE TABLE fees (
    fee_id       INT AUTO_INCREMENT PRIMARY KEY,
    student_id   INT NOT NULL,
    semester_id  INT NOT NULL,
    description  VARCHAR(100)  NOT NULL,               -- e.g. Tuition
    amount       DECIMAL(10,2) NOT NULL CHECK (amount > 0),
    due_date     DATE NOT NULL,
    FOREIGN KEY (student_id) REFERENCES students(person_id)
        ON DELETE RESTRICT ON UPDATE CASCADE,
    FOREIGN KEY (semester_id) REFERENCES semesters(semester_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE = InnoDB;

CREATE TABLE payments (
    payment_id      INT AUTO_INCREMENT PRIMARY KEY,
    fee_id          INT NOT NULL,
    amount_paid     DECIMAL(10,2) NOT NULL CHECK (amount_paid > 0),
    payment_date    DATE NOT NULL,
    payment_method  ENUM('Cash', 'Bank Transfer', 'Mobile Money', 'Card') NOT NULL,
    reference       VARCHAR(50),
    FOREIGN KEY (fee_id) REFERENCES fees(fee_id)
        ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE = InnoDB;

-- =============================================================
-- Starting data: one admin login so the app can be used at once
-- Username: admin   Password: admin123
-- =============================================================

INSERT INTO persons (first_name, last_name, gender, date_of_birth, nationality, phone, email)
VALUES ('System', 'Administrator', 'Male', '1990-01-01', 'Ghanaian', '0000000000', 'admin@uarms.local');

INSERT INTO admin_staff (person_id, job_title, hire_date)
VALUES (LAST_INSERT_ID(), 'System Administrator', '2026-01-01');

INSERT INTO users (person_id, username, password_hash, role)
VALUES ((SELECT person_id FROM persons WHERE email = 'admin@uarms.local'),
        'admin', SHA2('admin123', 256), 'Admin');

-- =============================================================
-- Grading scale and class of degree (Member 3)
-- Source: Scholaro's listing of the Ashesi University grading scale.
-- CHECK these against the Ashesi Student Handbook before submitting.
-- Upper limits end in .99 so every score from 0 to 100 has a grade.
-- =============================================================

INSERT INTO grade_scale (letter_grade, min_score, max_score, grade_point) VALUES
('A+', 85.00, 100.00, 4.00),
('A',  80.00,  84.99, 4.00),
('B+', 75.00,  79.99, 3.50),
('B',  70.00,  74.99, 3.00),
('C+', 65.00,  69.99, 2.50),
('C',  60.00,  64.99, 2.00),
('D+', 55.00,  59.99, 1.50),
('D',  50.00,  54.99, 1.00),
('E',   0.00,  49.99, 0.00);

INSERT INTO degree_classes (class_name, min_gpa, max_gpa) VALUES
('First Class',        3.60, 4.00),
('Second Class Upper', 3.00, 3.59),
('Second Class Lower', 2.50, 2.99),
('Third Class',        2.00, 2.49),
('Pass',               1.00, 1.99);
