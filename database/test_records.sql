-- =============================================================
-- UARMS - Member 3 test data (for testing grades, fees and reports alone)
--
-- Run this AFTER schema.sql, on your own laptop only.
-- It makes its own small set of people, courses and enrollments,
-- so you don't have to wait for Members 1 and 2.
-- Do not load it together with the other members' sample files.
--
-- Test logins (password for all: pass123)
--   lect1  - lecturer Kwame Mensah (teaches TST101-TST104)
--   stu1   - Ama Owusu    (good grades, enough credits -> First Class)
--   stu2   - Kofi Boateng (average grades, enough credits -> Second Class Lower)
--   stu3   - Esi Appiah   (not enough credits -> not on graduating list)
-- =============================================================

USE uarms;

-- ---------- Department, programme, semesters ----------

INSERT INTO departments (department_code, department_name)
VALUES ('TST', 'Test Department');
SET @dept = LAST_INSERT_ID();

-- required_credits is small (4) so test students can graduate
INSERT INTO programmes (department_id, programme_name, degree_type, duration_years, required_credits)
VALUES (@dept, 'Test BSc Computer Science', 'BSc', 4, 4.0);
SET @prog = LAST_INSERT_ID();

INSERT INTO semesters (semester_name, academic_year, start_date, end_date)
VALUES ('Test Fall 2025', '2025/2026', '2025-08-25', '2025-12-12');
SET @sem1 = LAST_INSERT_ID();

INSERT INTO semesters (semester_name, academic_year, start_date, end_date)
VALUES ('Test Spring 2026', '2025/2026', '2026-01-19', '2026-05-08');
SET @sem2 = LAST_INSERT_ID();

-- ---------- Lecturer ----------

INSERT INTO persons (first_name, last_name, gender, date_of_birth, nationality, phone, email)
VALUES ('Kwame', 'Mensah', 'Male', '1980-03-14', 'Ghanaian', '0240000001', 'kwame.mensah@test.uarms');
SET @lect = LAST_INSERT_ID();
INSERT INTO faculty (person_id, department_id, academic_rank, highest_qualification, specialization, hire_date)
VALUES (@lect, @dept, 'Lecturer', 'PhD Computer Science', 'Databases', '2020-08-01');
INSERT INTO users (person_id, username, password_hash, role)
VALUES (@lect, 'lect1', SHA2('pass123', 256), 'Faculty');

-- ---------- Students ----------

INSERT INTO persons (first_name, last_name, gender, date_of_birth, nationality, phone, email)
VALUES ('Ama', 'Owusu', 'Female', '2004-05-02', 'Ghanaian', '0240000002', 'ama.owusu@test.uarms');
SET @ama = LAST_INSERT_ID();
INSERT INTO students (person_id, programme_id, admission_year, status)
VALUES (@ama, @prog, 2022, 'Active');
INSERT INTO users (person_id, username, password_hash, role)
VALUES (@ama, 'stu1', SHA2('pass123', 256), 'Student');

INSERT INTO persons (first_name, last_name, gender, date_of_birth, nationality, phone, email)
VALUES ('Kofi', 'Boateng', 'Male', '2003-11-20', 'Ghanaian', '0240000003', 'kofi.boateng@test.uarms');
SET @kofi = LAST_INSERT_ID();
INSERT INTO students (person_id, programme_id, admission_year, status)
VALUES (@kofi, @prog, 2022, 'Active');
INSERT INTO users (person_id, username, password_hash, role)
VALUES (@kofi, 'stu2', SHA2('pass123', 256), 'Student');

INSERT INTO persons (first_name, last_name, gender, date_of_birth, nationality, phone, email)
VALUES ('Esi', 'Appiah', 'Female', '2005-01-09', 'Ghanaian', '0240000004', 'esi.appiah@test.uarms');
SET @esi = LAST_INSERT_ID();
INSERT INTO students (person_id, programme_id, admission_year, status)
VALUES (@esi, @prog, 2023, 'Active');
INSERT INTO users (person_id, username, password_hash, role)
VALUES (@esi, 'stu3', SHA2('pass123', 256), 'Student');

-- ---------- Courses (all taught by the test lecturer) ----------

INSERT INTO courses (course_code, course_title, credits, department_id, lecturer_id)
VALUES ('TST101', 'Test Programming I', 1.0, @dept, @lect);
SET @c1 = LAST_INSERT_ID();
INSERT INTO courses (course_code, course_title, credits, department_id, lecturer_id)
VALUES ('TST102', 'Test Discrete Maths', 1.0, @dept, @lect);
SET @c2 = LAST_INSERT_ID();
INSERT INTO courses (course_code, course_title, credits, department_id, lecturer_id)
VALUES ('TST103', 'Test Databases', 1.0, @dept, @lect);
SET @c3 = LAST_INSERT_ID();
INSERT INTO courses (course_code, course_title, credits, department_id, lecturer_id)
VALUES ('TST104', 'Test Programming II', 1.0, @dept, @lect);
SET @c4 = LAST_INSERT_ID();

-- ---------- Enrollments and grades ----------
-- Ama: 4 courses, CGPA 3.88 -> First Class
INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (@ama, @c1, @sem1);
INSERT INTO grades (enrollment_id, score, letter_grade, graded_by) VALUES (LAST_INSERT_ID(), 90, 'A+', @lect);
INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (@ama, @c2, @sem1);
INSERT INTO grades (enrollment_id, score, letter_grade, graded_by) VALUES (LAST_INSERT_ID(), 82, 'A', @lect);
INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (@ama, @c3, @sem2);
INSERT INTO grades (enrollment_id, score, letter_grade, graded_by) VALUES (LAST_INSERT_ID(), 88, 'A+', @lect);
INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (@ama, @c4, @sem2);
INSERT INTO grades (enrollment_id, score, letter_grade, graded_by) VALUES (LAST_INSERT_ID(), 77, 'B+', @lect);

-- Kofi: 4 courses, CGPA 2.63 -> Second Class Lower
INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (@kofi, @c1, @sem1);
INSERT INTO grades (enrollment_id, score, letter_grade, graded_by) VALUES (LAST_INSERT_ID(), 72, 'B', @lect);
INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (@kofi, @c2, @sem1);
INSERT INTO grades (enrollment_id, score, letter_grade, graded_by) VALUES (LAST_INSERT_ID(), 66, 'C+', @lect);
INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (@kofi, @c3, @sem2);
INSERT INTO grades (enrollment_id, score, letter_grade, graded_by) VALUES (LAST_INSERT_ID(), 74, 'B', @lect);
INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (@kofi, @c4, @sem2);
INSERT INTO grades (enrollment_id, score, letter_grade, graded_by) VALUES (LAST_INSERT_ID(), 61, 'C', @lect);

-- Esi: 2 graded courses (one failed) + 1 course not graded yet (for testing "Enter a grade")
INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (@esi, @c1, @sem1);
INSERT INTO grades (enrollment_id, score, letter_grade, graded_by) VALUES (LAST_INSERT_ID(), 55, 'D+', @lect);
INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (@esi, @c2, @sem1);
INSERT INTO grades (enrollment_id, score, letter_grade, graded_by) VALUES (LAST_INSERT_ID(), 45, 'E', @lect);
INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (@esi, @c3, @sem2);

-- ---------- Fees and payments (GHS) ----------
-- Ama: fully paid. Kofi: part paid. Esi: nothing paid.
INSERT INTO fees (student_id, semester_id, description, amount, due_date)
VALUES (@ama, @sem2, 'Tuition', 5000.00, '2026-01-30');
INSERT INTO payments (fee_id, amount_paid, payment_date, payment_method, reference)
VALUES (LAST_INSERT_ID(), 5000.00, '2026-01-20', 'Bank Transfer', 'TEST-0001');

INSERT INTO fees (student_id, semester_id, description, amount, due_date)
VALUES (@kofi, @sem2, 'Tuition', 5000.00, '2026-01-30');
INSERT INTO payments (fee_id, amount_paid, payment_date, payment_method, reference)
VALUES (LAST_INSERT_ID(), 2000.00, '2026-01-25', 'Mobile Money', 'TEST-0002');

INSERT INTO fees (student_id, semester_id, description, amount, due_date)
VALUES (@esi, @sem2, 'Tuition', 5000.00, '2026-01-30');
