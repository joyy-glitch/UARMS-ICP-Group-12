-- phpMyAdmin SQL Dump
-- version 5.2.1
-- https://www.phpmyadmin.net/
--
-- Host: 127.0.0.1
-- Generation Time: Dec 08, 2026 at 09:11 PM
-- Server version: 10.4.32-MariaDB
-- PHP Version: 8.2.12

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Database: `uarms`
--
CREATE DATABASE IF NOT EXISTS `uarms` DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
USE `uarms`;

-- --------------------------------------------------------

--
-- Table structure for table `admin_staff`
--

CREATE TABLE `admin_staff` (
  `person_id` int(11) NOT NULL,
  `job_title` varchar(50) NOT NULL,
  `office` varchar(50) DEFAULT NULL,
  `hire_date` date NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `admin_staff`
--

INSERT INTO `admin_staff` (`person_id`, `job_title`, `office`, `hire_date`) VALUES
(10001, 'System Administrator', NULL, '2026-01-01');

-- --------------------------------------------------------

--
-- Table structure for table `courses`
--

CREATE TABLE `courses` (
  `course_id` int(11) NOT NULL,
  `course_code` varchar(10) NOT NULL,
  `course_title` varchar(100) NOT NULL,
  `credits` decimal(3,1) NOT NULL DEFAULT 1.0,
  `department_id` int(11) NOT NULL,
  `lecturer_id` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `courses`
--

INSERT INTO `courses` (`course_id`, `course_code`, `course_title`, `credits`, `department_id`, `lecturer_id`) VALUES
(1, 'TST101', 'Test Programming I', 1.0, 1, 10002),
(2, 'TST102', 'Test Discrete Maths', 1.0, 1, 10002),
(3, 'TST103', 'Test Databases', 1.0, 1, 10002),
(4, 'TST104', 'Test Programming II', 1.0, 1, 10002);

-- --------------------------------------------------------

--
-- Table structure for table `degree_classes`
--

CREATE TABLE `degree_classes` (
  `class_id` int(11) NOT NULL,
  `class_name` varchar(50) NOT NULL,
  `min_gpa` decimal(3,2) NOT NULL,
  `max_gpa` decimal(3,2) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `degree_classes`
--

INSERT INTO `degree_classes` (`class_id`, `class_name`, `min_gpa`, `max_gpa`) VALUES
(1, 'First Class', 3.60, 4.00),
(2, 'Second Class Upper', 3.00, 3.59),
(3, 'Second Class Lower', 2.50, 2.99),
(4, 'Third Class', 2.00, 2.49),
(5, 'Pass', 1.00, 1.99);

-- --------------------------------------------------------

--
-- Table structure for table `departments`
--

CREATE TABLE `departments` (
  `department_id` int(11) NOT NULL,
  `department_code` varchar(10) NOT NULL,
  `department_name` varchar(100) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `departments`
--

INSERT INTO `departments` (`department_id`, `department_code`, `department_name`) VALUES
(1, 'TST', 'Test Department');

-- --------------------------------------------------------

--
-- Table structure for table `enrollments`
--

CREATE TABLE `enrollments` (
  `enrollment_id` int(11) NOT NULL,
  `student_id` int(11) NOT NULL,
  `course_id` int(11) NOT NULL,
  `semester_id` int(11) NOT NULL,
  `enrolled_on` datetime DEFAULT current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `enrollments`
--

INSERT INTO `enrollments` (`enrollment_id`, `student_id`, `course_id`, `semester_id`, `enrolled_on`) VALUES
(1, 10003, 1, 1, '2026-12-06 02:31:01'),
(2, 10003, 2, 1, '2026-12-06 02:31:01'),
(3, 10003, 3, 2, '2026-12-06 02:31:01'),
(4, 10003, 4, 2, '2026-12-06 02:31:01'),
(5, 10004, 1, 1, '2026-12-06 02:31:01'),
(6, 10004, 2, 1, '2026-12-06 02:31:01'),
(7, 10004, 3, 2, '2026-12-06 02:31:01'),
(8, 10004, 4, 2, '2026-12-06 02:31:01'),
(9, 10005, 1, 1, '2026-12-06 02:31:01'),
(10, 10005, 2, 1, '2026-12-06 02:31:01'),
(11, 10005, 3, 2, '2026-12-06 02:31:01');

-- --------------------------------------------------------

--
-- Table structure for table `faculty`
--

CREATE TABLE `faculty` (
  `person_id` int(11) NOT NULL,
  `department_id` int(11) NOT NULL,
  `academic_rank` varchar(50) NOT NULL,
  `highest_qualification` varchar(100) NOT NULL,
  `specialization` varchar(100) DEFAULT NULL,
  `hire_date` date NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `faculty`
--

INSERT INTO `faculty` (`person_id`, `department_id`, `academic_rank`, `highest_qualification`, `specialization`, `hire_date`) VALUES
(10002, 1, 'Lecturer', 'PhD Computer Science', 'Databases', '2020-08-01');

-- --------------------------------------------------------

--
-- Table structure for table `fees`
--

CREATE TABLE `fees` (
  `fee_id` int(11) NOT NULL,
  `student_id` int(11) NOT NULL,
  `semester_id` int(11) NOT NULL,
  `description` varchar(100) NOT NULL,
  `amount` decimal(10,2) NOT NULL CHECK (`amount` > 0),
  `due_date` date NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `fees`
--

INSERT INTO `fees` (`fee_id`, `student_id`, `semester_id`, `description`, `amount`, `due_date`) VALUES
(1, 10003, 2, 'Tuition', 5000.00, '2026-01-30'),
(2, 10004, 2, 'Tuition', 5000.00, '2026-01-30'),
(3, 10005, 2, 'Tuition', 5000.00, '2026-01-30');

-- --------------------------------------------------------

--
-- Table structure for table `grades`
--

CREATE TABLE `grades` (
  `grade_id` int(11) NOT NULL,
  `enrollment_id` int(11) NOT NULL,
  `score` decimal(5,2) NOT NULL CHECK (`score` between 0 and 100),
  `letter_grade` varchar(2) NOT NULL,
  `graded_by` int(11) DEFAULT NULL,
  `graded_on` datetime DEFAULT current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `grades`
--

INSERT INTO `grades` (`grade_id`, `enrollment_id`, `score`, `letter_grade`, `graded_by`, `graded_on`) VALUES
(1, 1, 90.00, 'A+', 10002, '2026-12-06 02:31:01'),
(2, 2, 82.00, 'A', 10002, '2026-12-06 02:31:01'),
(3, 3, 88.00, 'A+', 10002, '2026-12-06 02:31:01'),
(4, 4, 77.00, 'B+', 10002, '2026-12-06 02:31:01'),
(5, 5, 72.00, 'B', 10002, '2026-12-06 02:31:01'),
(6, 6, 66.00, 'C+', 10002, '2026-12-06 02:31:01'),
(7, 7, 74.00, 'B', 10002, '2026-12-06 02:31:01'),
(8, 8, 61.00, 'C', 10002, '2026-12-06 02:31:01'),
(9, 9, 55.00, 'D+', 10002, '2026-12-06 02:31:01'),
(10, 10, 45.00, 'E', 10002, '2026-12-06 02:31:01');

-- --------------------------------------------------------

--
-- Table structure for table `grade_scale`
--

CREATE TABLE `grade_scale` (
  `letter_grade` varchar(2) NOT NULL,
  `min_score` decimal(5,2) NOT NULL,
  `max_score` decimal(5,2) NOT NULL,
  `grade_point` decimal(3,2) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `grade_scale`
--

INSERT INTO `grade_scale` (`letter_grade`, `min_score`, `max_score`, `grade_point`) VALUES
('A', 80.00, 84.99, 4.00),
('A+', 85.00, 100.00, 4.00),
('B', 70.00, 74.99, 3.00),
('B+', 75.00, 79.99, 3.50),
('C', 60.00, 64.99, 2.00),
('C+', 65.00, 69.99, 2.50),
('D', 50.00, 54.99, 1.00),
('D+', 55.00, 59.99, 1.50),
('E', 0.00, 49.99, 0.00);

-- --------------------------------------------------------

--
-- Table structure for table `payments`
--

CREATE TABLE `payments` (
  `payment_id` int(11) NOT NULL,
  `fee_id` int(11) NOT NULL,
  `amount_paid` decimal(10,2) NOT NULL CHECK (`amount_paid` > 0),
  `payment_date` date NOT NULL,
  `payment_method` enum('Cash','Bank Transfer','Mobile Money','Card') NOT NULL,
  `reference` varchar(50) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `payments`
--

INSERT INTO `payments` (`payment_id`, `fee_id`, `amount_paid`, `payment_date`, `payment_method`, `reference`) VALUES
(1, 1, 5000.00, '2026-01-20', 'Bank Transfer', 'TEST-0001'),
(2, 2, 2000.00, '2026-01-25', 'Mobile Money', 'TEST-0002');

-- --------------------------------------------------------

--
-- Table structure for table `persons`
--

CREATE TABLE `persons` (
  `person_id` int(11) NOT NULL,
  `first_name` varchar(50) NOT NULL,
  `last_name` varchar(50) NOT NULL,
  `other_names` varchar(50) DEFAULT NULL,
  `gender` enum('Male','Female') NOT NULL,
  `date_of_birth` date NOT NULL,
  `nationality` varchar(50) NOT NULL,
  `phone` varchar(20) NOT NULL,
  `email` varchar(100) NOT NULL,
  `address` varchar(200) DEFAULT NULL,
  `created_at` datetime DEFAULT current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `persons`
--

INSERT INTO `persons` (`person_id`, `first_name`, `last_name`, `other_names`, `gender`, `date_of_birth`, `nationality`, `phone`, `email`, `address`, `created_at`) VALUES
(10001, 'System', 'Administrator', NULL, 'Male', '1990-01-01', 'Ghanaian', '0000000000', 'admin@uarms.local', NULL, '2026-12-06 02:28:12'),
(10002, 'Kwame', 'Mensah', NULL, 'Male', '1980-03-14', 'Ghanaian', '0240000001', 'kwame.mensah@test.uarms', NULL, '2026-12-06 02:31:01'),
(10003, 'Ama', 'Owusu', NULL, 'Female', '2004-05-02', 'Ghanaian', '0240000002', 'ama.owusu@test.uarms', NULL, '2026-12-06 02:31:01'),
(10004, 'Kofi', 'Boateng', NULL, 'Male', '2003-11-20', 'Ghanaian', '0240000003', 'kofi.boateng@test.uarms', NULL, '2026-12-06 02:31:01'),
(10005, 'Esi', 'Appiah', NULL, 'Female', '2005-01-09', 'Ghanaian', '0240000004', 'esi.appiah@test.uarms', NULL, '2026-12-06 02:31:01'),
(10006, 'Joy', 'Addy', 'Naa Ayi-Kooley', 'Female', '2007-02-26', 'Ghanaian', '0555772611', 'joy.addy@ashesi.edu.gh', 'N/A', '2026-12-08 01:52:17');

-- --------------------------------------------------------

--
-- Table structure for table `programmes`
--

CREATE TABLE `programmes` (
  `programme_id` int(11) NOT NULL,
  `department_id` int(11) NOT NULL,
  `programme_name` varchar(100) NOT NULL,
  `degree_type` varchar(20) NOT NULL,
  `duration_years` int(11) NOT NULL DEFAULT 4,
  `required_credits` decimal(5,1) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `programmes`
--

INSERT INTO `programmes` (`programme_id`, `department_id`, `programme_name`, `degree_type`, `duration_years`, `required_credits`) VALUES
(1, 1, 'Test BSc Computer Science', 'BSc', 4, 4.0);

-- --------------------------------------------------------

--
-- Table structure for table `semesters`
--

CREATE TABLE `semesters` (
  `semester_id` int(11) NOT NULL,
  `semester_name` varchar(20) NOT NULL,
  `academic_year` varchar(9) NOT NULL,
  `start_date` date NOT NULL,
  `end_date` date NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `semesters`
--

INSERT INTO `semesters` (`semester_id`, `semester_name`, `academic_year`, `start_date`, `end_date`) VALUES
(1, 'Test Fall 2025', '2025/2026', '2025-08-25', '2025-12-12'),
(2, 'Test Spring 2026', '2025/2026', '2026-01-19', '2026-05-08');

-- --------------------------------------------------------

--
-- Table structure for table `students`
--

CREATE TABLE `students` (
  `person_id` int(11) NOT NULL,
  `programme_id` int(11) NOT NULL,
  `admission_year` int(11) NOT NULL,
  `previous_school` varchar(100) DEFAULT NULL,
  `guardian_name` varchar(100) DEFAULT NULL,
  `guardian_phone` varchar(20) DEFAULT NULL,
  `status` enum('Active','Graduated','Withdrawn','Suspended') NOT NULL DEFAULT 'Active'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `students`
--

INSERT INTO `students` (`person_id`, `programme_id`, `admission_year`, `previous_school`, `guardian_name`, `guardian_phone`, `status`) VALUES
(10003, 1, 2022, NULL, NULL, NULL, 'Active'),
(10004, 1, 2022, NULL, NULL, NULL, 'Active'),
(10005, 1, 2023, NULL, NULL, NULL, 'Active'),
(10006, 1, 2025, 'N/A', 'N/A', '0242621964', 'Active');

-- --------------------------------------------------------

--
-- Table structure for table `users`
--

CREATE TABLE `users` (
  `user_id` int(11) NOT NULL,
  `person_id` int(11) NOT NULL,
  `username` varchar(50) NOT NULL,
  `password_hash` char(64) NOT NULL,
  `role` enum('Admin','Faculty','Student') NOT NULL,
  `is_active` tinyint(1) NOT NULL DEFAULT 1
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci;

--
-- Dumping data for table `users`
--

INSERT INTO `users` (`user_id`, `person_id`, `username`, `password_hash`, `role`, `is_active`) VALUES
(1, 10001, 'admin', '240be518fabd2724ddb6f04eeb1da5967448d7e831c08c8fa822809f74c720a9', 'Admin', 1),
(2, 10002, 'lect1', '9b8769a4a742959a2d0298c36fb70623f2dfacda8436237df08d8dfd5b37374c', 'Faculty', 1),
(3, 10003, 'stu1', '9b8769a4a742959a2d0298c36fb70623f2dfacda8436237df08d8dfd5b37374c', 'Student', 1),
(4, 10004, 'stu2', '9b8769a4a742959a2d0298c36fb70623f2dfacda8436237df08d8dfd5b37374c', 'Student', 1),
(5, 10005, 'stu3', '9b8769a4a742959a2d0298c36fb70623f2dfacda8436237df08d8dfd5b37374c', 'Student', 1),
(6, 10006, 'joy.addy', '814b8679e06c5f27c0e4e794e85d4923cab6e9882a52f474c78e99b304096dd6', 'Student', 1);

--
-- Indexes for dumped tables
--

--
-- Indexes for table `admin_staff`
--
ALTER TABLE `admin_staff`
  ADD PRIMARY KEY (`person_id`);

--
-- Indexes for table `courses`
--
ALTER TABLE `courses`
  ADD PRIMARY KEY (`course_id`),
  ADD UNIQUE KEY `course_code` (`course_code`),
  ADD KEY `department_id` (`department_id`),
  ADD KEY `lecturer_id` (`lecturer_id`);

--
-- Indexes for table `degree_classes`
--
ALTER TABLE `degree_classes`
  ADD PRIMARY KEY (`class_id`),
  ADD UNIQUE KEY `class_name` (`class_name`);

--
-- Indexes for table `departments`
--
ALTER TABLE `departments`
  ADD PRIMARY KEY (`department_id`),
  ADD UNIQUE KEY `department_code` (`department_code`),
  ADD UNIQUE KEY `department_name` (`department_name`);

--
-- Indexes for table `enrollments`
--
ALTER TABLE `enrollments`
  ADD PRIMARY KEY (`enrollment_id`),
  ADD UNIQUE KEY `student_id` (`student_id`,`course_id`,`semester_id`),
  ADD KEY `course_id` (`course_id`),
  ADD KEY `semester_id` (`semester_id`);

--
-- Indexes for table `faculty`
--
ALTER TABLE `faculty`
  ADD PRIMARY KEY (`person_id`),
  ADD KEY `department_id` (`department_id`);

--
-- Indexes for table `fees`
--
ALTER TABLE `fees`
  ADD PRIMARY KEY (`fee_id`),
  ADD KEY `student_id` (`student_id`),
  ADD KEY `semester_id` (`semester_id`);

--
-- Indexes for table `grades`
--
ALTER TABLE `grades`
  ADD PRIMARY KEY (`grade_id`),
  ADD UNIQUE KEY `enrollment_id` (`enrollment_id`),
  ADD KEY `letter_grade` (`letter_grade`),
  ADD KEY `graded_by` (`graded_by`);

--
-- Indexes for table `grade_scale`
--
ALTER TABLE `grade_scale`
  ADD PRIMARY KEY (`letter_grade`);

--
-- Indexes for table `payments`
--
ALTER TABLE `payments`
  ADD PRIMARY KEY (`payment_id`),
  ADD KEY `fee_id` (`fee_id`);

--
-- Indexes for table `persons`
--
ALTER TABLE `persons`
  ADD PRIMARY KEY (`person_id`),
  ADD UNIQUE KEY `email` (`email`),
  ADD KEY `idx_persons_name` (`last_name`,`first_name`);

--
-- Indexes for table `programmes`
--
ALTER TABLE `programmes`
  ADD PRIMARY KEY (`programme_id`),
  ADD UNIQUE KEY `programme_name` (`programme_name`),
  ADD KEY `department_id` (`department_id`);

--
-- Indexes for table `semesters`
--
ALTER TABLE `semesters`
  ADD PRIMARY KEY (`semester_id`),
  ADD UNIQUE KEY `semester_name` (`semester_name`);

--
-- Indexes for table `students`
--
ALTER TABLE `students`
  ADD PRIMARY KEY (`person_id`),
  ADD KEY `programme_id` (`programme_id`);

--
-- Indexes for table `users`
--
ALTER TABLE `users`
  ADD PRIMARY KEY (`user_id`),
  ADD UNIQUE KEY `person_id` (`person_id`),
  ADD UNIQUE KEY `username` (`username`);

--
-- AUTO_INCREMENT for dumped tables
--

--
-- AUTO_INCREMENT for table `courses`
--
ALTER TABLE `courses`
  MODIFY `course_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=5;

--
-- AUTO_INCREMENT for table `degree_classes`
--
ALTER TABLE `degree_classes`
  MODIFY `class_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=6;

--
-- AUTO_INCREMENT for table `departments`
--
ALTER TABLE `departments`
  MODIFY `department_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=2;

--
-- AUTO_INCREMENT for table `enrollments`
--
ALTER TABLE `enrollments`
  MODIFY `enrollment_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=12;

--
-- AUTO_INCREMENT for table `fees`
--
ALTER TABLE `fees`
  MODIFY `fee_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=4;

--
-- AUTO_INCREMENT for table `grades`
--
ALTER TABLE `grades`
  MODIFY `grade_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=11;

--
-- AUTO_INCREMENT for table `payments`
--
ALTER TABLE `payments`
  MODIFY `payment_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=3;

--
-- AUTO_INCREMENT for table `persons`
--
ALTER TABLE `persons`
  MODIFY `person_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=10007;

--
-- AUTO_INCREMENT for table `programmes`
--
ALTER TABLE `programmes`
  MODIFY `programme_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=2;

--
-- AUTO_INCREMENT for table `semesters`
--
ALTER TABLE `semesters`
  MODIFY `semester_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=3;

--
-- AUTO_INCREMENT for table `users`
--
ALTER TABLE `users`
  MODIFY `user_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=7;

--
-- Constraints for dumped tables
--

--
-- Constraints for table `admin_staff`
--
ALTER TABLE `admin_staff`
  ADD CONSTRAINT `admin_staff_ibfk_1` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Constraints for table `courses`
--
ALTER TABLE `courses`
  ADD CONSTRAINT `courses_ibfk_1` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `courses_ibfk_2` FOREIGN KEY (`lecturer_id`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL ON UPDATE CASCADE;

--
-- Constraints for table `enrollments`
--
ALTER TABLE `enrollments`
  ADD CONSTRAINT `enrollments_ibfk_1` FOREIGN KEY (`student_id`) REFERENCES `students` (`person_id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `enrollments_ibfk_2` FOREIGN KEY (`course_id`) REFERENCES `courses` (`course_id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `enrollments_ibfk_3` FOREIGN KEY (`semester_id`) REFERENCES `semesters` (`semester_id`) ON UPDATE CASCADE;

--
-- Constraints for table `faculty`
--
ALTER TABLE `faculty`
  ADD CONSTRAINT `faculty_ibfk_1` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `faculty_ibfk_2` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`) ON UPDATE CASCADE;

--
-- Constraints for table `fees`
--
ALTER TABLE `fees`
  ADD CONSTRAINT `fees_ibfk_1` FOREIGN KEY (`student_id`) REFERENCES `students` (`person_id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fees_ibfk_2` FOREIGN KEY (`semester_id`) REFERENCES `semesters` (`semester_id`) ON UPDATE CASCADE;

--
-- Constraints for table `grades`
--
ALTER TABLE `grades`
  ADD CONSTRAINT `grades_ibfk_1` FOREIGN KEY (`enrollment_id`) REFERENCES `enrollments` (`enrollment_id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `grades_ibfk_2` FOREIGN KEY (`letter_grade`) REFERENCES `grade_scale` (`letter_grade`) ON UPDATE CASCADE,
  ADD CONSTRAINT `grades_ibfk_3` FOREIGN KEY (`graded_by`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL ON UPDATE CASCADE;

--
-- Constraints for table `payments`
--
ALTER TABLE `payments`
  ADD CONSTRAINT `payments_ibfk_1` FOREIGN KEY (`fee_id`) REFERENCES `fees` (`fee_id`) ON UPDATE CASCADE;

--
-- Constraints for table `programmes`
--
ALTER TABLE `programmes`
  ADD CONSTRAINT `programmes_ibfk_1` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`) ON UPDATE CASCADE;

--
-- Constraints for table `students`
--
ALTER TABLE `students`
  ADD CONSTRAINT `students_ibfk_1` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `students_ibfk_2` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`programme_id`) ON UPDATE CASCADE;

--
-- Constraints for table `users`
--
ALTER TABLE `users`
  ADD CONSTRAINT `users_ibfk_1` FOREIGN KEY (`person_id`) REFERENCES `persons` (`person_id`) ON DELETE CASCADE ON UPDATE CASCADE;
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;

CREATE USER IF NOT EXISTS 'uarms_app'@'localhost' IDENTIFIED BY 'Uarms#2026';
CREATE USER IF NOT EXISTS 'uarms_app'@'127.0.0.1' IDENTIFIED BY 'Uarms#2026';
GRANT SELECT, INSERT, UPDATE, DELETE ON uarms.* TO 'uarms_app'@'localhost';
GRANT SELECT, INSERT, UPDATE, DELETE ON uarms.* TO 'uarms_app'@'127.0.0.1';