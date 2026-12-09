-- phpMyAdmin SQL Dump
-- version 5.2.1
-- https://www.phpmyadmin.net/
--
-- Host: 127.0.0.1:3307
-- Generation Time: Dec 09, 2026 at 02:46 AM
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
CREATE DATABASE IF NOT EXISTS `uarms` DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci;
USE `uarms`;

-- --------------------------------------------------------

--
-- Table structure for table `admin_staff`
--

DROP TABLE IF EXISTS `admin_staff`;
CREATE TABLE `admin_staff` (
  `person_id` int(11) NOT NULL,
  `position` enum('Registrar','Asst. Registrar','Records Officer') NOT NULL,
  `access_level` tinyint(4) NOT NULL DEFAULT 1 CHECK (`access_level` between 1 and 3)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `admin_staff`
--

INSERT INTO `admin_staff` (`person_id`, `position`, `access_level`) VALUES
(1, 'Registrar', 3);

-- --------------------------------------------------------

--
-- Table structure for table `assessments`
--

DROP TABLE IF EXISTS `assessments`;
CREATE TABLE `assessments` (
  `assessment_id` int(11) NOT NULL,
  `component_id` int(11) NOT NULL,
  `title` varchar(100) NOT NULL,
  `max_score` decimal(6,2) NOT NULL CHECK (`max_score` > 0),
  `due_date` date DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `assessments`
--

INSERT INTO `assessments` (`assessment_id`, `component_id`, `title`, `max_score`, `due_date`) VALUES
(1, 1, 'Quiz 1', 20.00, '2026-09-11'),
(2, 1, 'Quiz 2', 20.00, '2026-09-25'),
(3, 2, 'Assignment 1', 50.00, '2026-10-02'),
(4, 3, 'Midterm', 60.00, '2026-10-16'),
(5, 6, 'Midterm', 50.00, '2026-10-15'),
(6, 8, 'Quiz 1', 10.00, '2026-09-10'),
(7, 8, 'Quiz 2', 10.00, '2026-09-24'),
(8, 9, 'Midterm', 50.00, '2026-10-14'),
(9, 11, 'Assignment 1', 30.00, '2026-09-30');

-- --------------------------------------------------------

--
-- Table structure for table `assessment_scores`
--

DROP TABLE IF EXISTS `assessment_scores`;
CREATE TABLE `assessment_scores` (
  `score_id` int(11) NOT NULL,
  `enrollment_id` int(11) NOT NULL,
  `assessment_id` int(11) NOT NULL,
  `score` decimal(6,2) NOT NULL CHECK (`score` >= 0),
  `feedback` text DEFAULT NULL,
  `graded_by` int(11) NOT NULL,
  `graded_at` datetime NOT NULL DEFAULT current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `assessment_scores`
--

INSERT INTO `assessment_scores` (`score_id`, `enrollment_id`, `assessment_id`, `score`, `feedback`, `graded_by`, `graded_at`) VALUES
(1, 64, 1, 18.00, NULL, 3, '2026-12-07 23:37:13'),
(2, 64, 2, 17.00, NULL, 3, '2026-12-07 23:37:13'),
(3, 64, 3, 46.00, NULL, 2, '2026-12-07 23:37:13'),
(4, 64, 4, 52.00, 'Excellent work on recursion.', 2, '2026-12-07 23:37:13'),
(5, 66, 1, 7.00, NULL, 3, '2026-12-07 23:37:13'),
(6, 66, 2, 9.00, NULL, 3, '2026-12-07 23:37:13'),
(7, 66, 3, 22.00, NULL, 2, '2026-12-07 23:37:13'),
(8, 66, 4, 21.00, 'Review loops and arrays before the final.', 2, '2026-12-07 23:37:13'),
(9, 68, 1, 14.00, NULL, 3, '2026-12-07 23:37:13'),
(10, 68, 2, 11.00, NULL, 3, '2026-12-07 23:37:13'),
(11, 68, 3, 38.00, NULL, 2, '2026-12-07 23:37:13'),
(12, 68, 4, 40.00, 'Good start; watch your array bounds.', 2, '2026-12-07 23:37:13'),
(13, 65, 5, 44.00, NULL, 2, '2026-12-07 23:37:13'),
(14, 67, 5, 19.00, 'See me during office hours.', 2, '2026-12-07 23:37:13'),
(15, 69, 5, 33.00, NULL, 2, '2026-12-07 23:37:13'),
(16, 70, 6, 8.00, NULL, 6, '2026-12-07 23:37:13'),
(17, 70, 7, 7.00, NULL, 6, '2026-12-07 23:37:13'),
(18, 70, 8, 39.00, 'Clear answers, show more working.', 6, '2026-12-07 23:37:13'),
(19, 73, 6, 9.00, NULL, 6, '2026-12-07 23:37:13'),
(20, 73, 7, 10.00, NULL, 6, '2026-12-07 23:37:13'),
(21, 73, 8, 45.00, 'Outstanding.', 6, '2026-12-07 23:37:13'),
(22, 76, 6, 4.00, NULL, 6, '2026-12-07 23:37:13'),
(23, 76, 7, 3.00, NULL, 6, '2026-12-07 23:37:13'),
(24, 76, 8, 17.00, 'Please come for extra help.', 6, '2026-12-07 23:37:13'),
(25, 71, 9, 21.00, NULL, 6, '2026-12-07 23:37:13'),
(26, 74, 9, 27.00, NULL, 6, '2026-12-07 23:37:13'),
(27, 77, 9, 9.00, NULL, 6, '2026-12-07 23:37:13');

-- --------------------------------------------------------

--
-- Table structure for table `attendance`
--

DROP TABLE IF EXISTS `attendance`;
CREATE TABLE `attendance` (
  `attendance_id` int(11) NOT NULL,
  `enrollment_id` int(11) NOT NULL,
  `session_date` date NOT NULL,
  `status` enum('PRESENT','ABSENT','LATE','EXCUSED') NOT NULL DEFAULT 'PRESENT',
  `recorded_by` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `attendance`
--

INSERT INTO `attendance` (`attendance_id`, `enrollment_id`, `session_date`, `status`, `recorded_by`) VALUES
(1, 70, '2026-09-02', 'PRESENT', 6),
(2, 73, '2026-09-02', 'PRESENT', 6),
(3, 76, '2026-09-02', 'PRESENT', 6),
(4, 70, '2026-09-09', 'PRESENT', 6),
(5, 73, '2026-09-09', 'PRESENT', 6),
(6, 76, '2026-09-09', 'ABSENT', 6),
(7, 70, '2026-09-16', 'LATE', 6),
(8, 73, '2026-09-16', 'PRESENT', 6),
(9, 76, '2026-09-16', 'ABSENT', 6),
(10, 70, '2026-09-23', 'PRESENT', 6),
(11, 73, '2026-09-23', 'PRESENT', 6),
(12, 76, '2026-09-23', 'ABSENT', 6),
(13, 70, '2026-09-30', 'PRESENT', 6),
(14, 73, '2026-09-30', 'PRESENT', 6),
(15, 76, '2026-09-30', 'EXCUSED', 6),
(16, 64, '2026-09-03', 'PRESENT', 3),
(17, 66, '2026-09-03', 'ABSENT', 3),
(18, 68, '2026-09-03', 'PRESENT', 3),
(19, 64, '2026-09-10', 'PRESENT', 3),
(20, 66, '2026-09-10', 'PRESENT', 3),
(21, 68, '2026-09-10', 'PRESENT', 3),
(22, 64, '2026-09-17', 'PRESENT', 3),
(23, 66, '2026-09-17', 'ABSENT', 3),
(24, 68, '2026-09-17', 'PRESENT', 3),
(25, 64, '2026-09-24', 'PRESENT', 3),
(26, 66, '2026-09-24', 'LATE', 3),
(27, 68, '2026-09-24', 'PRESENT', 3);

-- --------------------------------------------------------

--
-- Table structure for table `courses`
--

DROP TABLE IF EXISTS `courses`;
CREATE TABLE `courses` (
  `course_id` int(11) NOT NULL,
  `course_code` varchar(10) NOT NULL,
  `title` varchar(300) NOT NULL,
  `description` text DEFAULT NULL,
  `credits` decimal(3,1) NOT NULL CHECK (`credits` > 0),
  `level` smallint(6) NOT NULL CHECK (`level` in (100,200,300,400,500,600,700)),
  `department_id` int(11) NOT NULL,
  `is_active` tinyint(1) NOT NULL DEFAULT 1
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `courses`
--

INSERT INTO `courses` (`course_id`, `course_code`, `title`, `description`, `credits`, `level`, `department_id`, `is_active`) VALUES
(1, 'CS112', 'Computer Programming for CS', NULL, 1.0, 100, 1, 1),
(2, 'CS212', 'Computer Programming II', NULL, 1.0, 200, 1, 1),
(3, 'CS313', 'Intermediate Computer Programming', NULL, 1.0, 300, 1, 1),
(4, 'CS341', 'Web Technologies', NULL, 1.0, 300, 1, 1),
(5, 'CS111', 'Introduction to Computing', NULL, 1.0, 100, 1, 1),
(6, 'MATH141', 'Calculus I', NULL, 1.0, 100, 1, 1),
(7, 'MATH142', 'Calculus II', NULL, 1.0, 100, 1, 1),
(8, 'WRT111', 'Written and Oral Communication', NULL, 1.0, 100, 3, 1),
(9, 'CS221', 'Data Structures', NULL, 1.0, 200, 1, 1),
(10, 'CS222', 'Discrete Mathematics', NULL, 1.0, 200, 1, 1),
(11, 'CS323', 'Database Systems', NULL, 1.0, 300, 1, 1),
(12, 'CS331', 'Software Engineering', NULL, 1.0, 300, 1, 1),
(13, 'CS415', 'Applied Project', NULL, 1.0, 400, 1, 1),
(14, 'MIS201', 'Information Systems', NULL, 1.0, 200, 1, 1),
(15, 'BA101', 'Introduction to Business', NULL, 1.0, 100, 3, 1),
(16, 'ENG101', 'Introduction to Engineering', NULL, 1.0, 100, 2, 1);

-- --------------------------------------------------------

--
-- Table structure for table `course_offerings`
--

DROP TABLE IF EXISTS `course_offerings`;
CREATE TABLE `course_offerings` (
  `offering_id` int(11) NOT NULL,
  `course_id` int(11) NOT NULL,
  `term_id` int(11) NOT NULL,
  `lecturer_id` int(11) NOT NULL,
  `section` varchar(5) NOT NULL DEFAULT 'A',
  `capacity` int(11) NOT NULL DEFAULT 45 CHECK (`capacity` > 0),
  `status` enum('OPEN','FULL','CLOSED','CANCELLED') NOT NULL DEFAULT 'OPEN',
  `grades_published` tinyint(1) NOT NULL DEFAULT 0
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `course_offerings`
--

INSERT INTO `course_offerings` (`offering_id`, `course_id`, `term_id`, `lecturer_id`, `section`, `capacity`, `status`, `grades_published`) VALUES
(1, 3, 1, 2, 'A', 45, 'OPEN', 0),
(2, 5, 3, 6, 'A', 45, 'CLOSED', 1),
(3, 6, 3, 6, 'A', 45, 'CLOSED', 1),
(4, 8, 3, 6, 'A', 45, 'CLOSED', 1),
(5, 1, 4, 2, 'A', 45, 'CLOSED', 1),
(6, 7, 4, 6, 'A', 45, 'CLOSED', 1),
(7, 10, 4, 2, 'A', 45, 'CLOSED', 1),
(8, 2, 5, 2, 'A', 45, 'CLOSED', 1),
(9, 4, 5, 2, 'A', 45, 'CLOSED', 1),
(10, 14, 5, 2, 'A', 45, 'CLOSED', 1),
(11, 5, 5, 6, 'A', 45, 'CLOSED', 1),
(12, 6, 5, 6, 'A', 45, 'CLOSED', 1),
(13, 8, 5, 6, 'A', 45, 'CLOSED', 1),
(14, 3, 6, 2, 'A', 45, 'CLOSED', 1),
(15, 9, 6, 2, 'A', 45, 'CLOSED', 1),
(16, 11, 6, 2, 'A', 45, 'CLOSED', 1),
(17, 1, 6, 2, 'A', 45, 'CLOSED', 1),
(18, 7, 6, 6, 'A', 45, 'CLOSED', 1),
(19, 10, 6, 2, 'A', 45, 'CLOSED', 1),
(20, 5, 1, 6, 'A', 45, 'OPEN', 0),
(21, 6, 1, 6, 'A', 45, 'OPEN', 0),
(22, 8, 1, 6, 'A', 45, 'OPEN', 0),
(23, 2, 1, 2, 'A', 45, 'OPEN', 0),
(24, 14, 1, 2, 'A', 45, 'OPEN', 0),
(25, 1, 2, 2, 'A', 45, 'OPEN', 0),
(26, 2, 2, 2, 'A', 45, 'OPEN', 0),
(27, 7, 2, 6, 'A', 45, 'OPEN', 0),
(28, 12, 2, 2, 'A', 45, 'OPEN', 0),
(29, 15, 2, 6, 'A', 45, 'OPEN', 0);

-- --------------------------------------------------------

--
-- Table structure for table `course_prerequisites`
--

DROP TABLE IF EXISTS `course_prerequisites`;
CREATE TABLE `course_prerequisites` (
  `course_id` int(11) NOT NULL,
  `prereq_course_id` int(11) NOT NULL
) ;

--
-- Dumping data for table `course_prerequisites`
--

INSERT INTO `course_prerequisites` (`course_id`, `prereq_course_id`) VALUES
(2, 1),
(3, 2),
(7, 6),
(9, 2),
(11, 2),
(13, 3);

-- --------------------------------------------------------

--
-- Table structure for table `departments`
--

DROP TABLE IF EXISTS `departments`;
CREATE TABLE `departments` (
  `department_id` int(11) NOT NULL,
  `code` varchar(10) NOT NULL,
  `name` varchar(200) NOT NULL,
  `head_person_id` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `departments`
--

INSERT INTO `departments` (`department_id`, `code`, `name`, `head_person_id`) VALUES
(1, 'CSIS', 'Computer Science & Information Systems', 2),
(2, 'ENG', 'Engineering', NULL),
(3, 'BA', 'Business Administration', NULL);

-- --------------------------------------------------------

--
-- Table structure for table `enrollments`
--

DROP TABLE IF EXISTS `enrollments`;
CREATE TABLE `enrollments` (
  `enrollment_id` int(11) NOT NULL,
  `student_id` int(11) NOT NULL,
  `offering_id` int(11) NOT NULL,
  `enrolled_on` datetime NOT NULL DEFAULT current_timestamp(),
  `status` enum('REGISTERED','DROPPED','COMPLETED','INCOMPLETE') NOT NULL DEFAULT 'REGISTERED',
  `final_percentage` decimal(5,2) DEFAULT NULL,
  `letter_grade` varchar(2) DEFAULT NULL,
  `grade_point` decimal(3,2) DEFAULT NULL,
  `is_locked` tinyint(1) NOT NULL DEFAULT 0
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `enrollments`
--

INSERT INTO `enrollments` (`enrollment_id`, `student_id`, `offering_id`, `enrolled_on`, `status`, `final_percentage`, `letter_grade`, `grade_point`, `is_locked`) VALUES
(1, 7, 2, '2026-12-07 23:37:13', 'COMPLETED', 88.00, 'A+', 4.00, 1),
(2, 7, 3, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(3, 7, 4, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(4, 7, 5, '2026-12-07 23:37:13', 'COMPLETED', 88.00, 'A+', 4.00, 1),
(5, 7, 6, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(6, 7, 7, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(7, 7, 8, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(8, 7, 9, '2026-12-07 23:37:13', 'COMPLETED', 88.00, 'A+', 4.00, 1),
(9, 7, 10, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(10, 7, 14, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(11, 7, 15, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(12, 7, 16, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(13, 8, 2, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(14, 8, 3, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(15, 8, 4, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(16, 8, 5, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(17, 8, 6, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(18, 8, 7, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(19, 8, 8, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(20, 8, 9, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(21, 8, 10, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(22, 8, 14, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(23, 8, 15, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(24, 8, 16, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(25, 9, 2, '2026-12-07 23:37:13', 'COMPLETED', 67.00, 'C+', 2.50, 1),
(26, 9, 3, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(27, 9, 4, '2026-12-07 23:37:13', 'COMPLETED', 62.00, 'C', 2.00, 1),
(28, 9, 5, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(29, 9, 6, '2026-12-07 23:37:13', 'COMPLETED', 67.00, 'C+', 2.50, 1),
(30, 9, 7, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(31, 9, 8, '2026-12-07 23:37:13', 'COMPLETED', 67.00, 'C+', 2.50, 1),
(32, 9, 9, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(33, 9, 10, '2026-12-07 23:37:13', 'COMPLETED', 62.00, 'C', 2.00, 1),
(34, 9, 14, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(35, 9, 15, '2026-12-07 23:37:13', 'COMPLETED', 67.00, 'C+', 2.50, 1),
(36, 9, 16, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(37, 10, 2, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(38, 10, 3, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(39, 10, 4, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(40, 10, 5, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(41, 10, 6, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(42, 10, 7, '2026-12-07 23:37:13', 'COMPLETED', 67.00, 'C+', 2.50, 1),
(43, 10, 8, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(44, 10, 9, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(45, 10, 10, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(46, 11, 11, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(47, 11, 12, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(48, 11, 13, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(49, 11, 17, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(50, 11, 18, '2026-12-07 23:37:13', 'COMPLETED', 82.00, 'A', 4.00, 1),
(51, 11, 19, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(52, 12, 11, '2026-12-07 23:37:13', 'COMPLETED', 52.00, 'D', 1.00, 1),
(53, 12, 12, '2026-12-07 23:37:13', 'COMPLETED', 40.00, 'E', 0.00, 1),
(54, 12, 13, '2026-12-07 23:37:13', 'COMPLETED', 62.00, 'C', 2.00, 1),
(55, 12, 17, '2026-12-07 23:37:13', 'COMPLETED', 57.00, 'D+', 1.50, 1),
(56, 12, 18, '2026-12-07 23:37:13', 'COMPLETED', 40.00, 'E', 0.00, 1),
(57, 12, 19, '2026-12-07 23:37:13', 'COMPLETED', 52.00, 'D', 1.00, 1),
(58, 13, 11, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(59, 13, 12, '2026-12-07 23:37:13', 'COMPLETED', 67.00, 'C+', 2.50, 1),
(60, 13, 13, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(61, 13, 17, '2026-12-07 23:37:13', 'COMPLETED', 77.00, 'B+', 3.50, 1),
(62, 13, 18, '2026-12-07 23:37:13', 'COMPLETED', 62.00, 'C', 2.00, 1),
(63, 13, 19, '2026-12-07 23:37:13', 'COMPLETED', 72.00, 'B', 3.00, 1),
(64, 11, 23, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(65, 11, 24, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(66, 12, 23, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(67, 12, 24, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(68, 13, 23, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(69, 13, 24, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(70, 5, 20, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(71, 5, 21, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(72, 5, 22, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(73, 14, 20, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(74, 14, 21, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(75, 14, 22, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(76, 15, 20, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(77, 15, 21, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0),
(78, 15, 22, '2026-12-07 23:37:13', 'REGISTERED', NULL, NULL, NULL, 0);

-- --------------------------------------------------------

--
-- Table structure for table `faculty`
--

DROP TABLE IF EXISTS `faculty`;
CREATE TABLE `faculty` (
  `person_id` int(11) NOT NULL,
  `highest_qualification` enum('PhD','MPhil','MSc/MA','BSc/BA') NOT NULL,
  `institution` varchar(200) DEFAULT NULL,
  `specialization` varchar(200) DEFAULT NULL,
  `years_experience` int(11) NOT NULL DEFAULT 0,
  `academic_rank` varchar(50) DEFAULT NULL,
  `supervisor_id` int(11) DEFAULT NULL,
  `intern_start` date DEFAULT NULL,
  `intern_end` date DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `faculty`
--

INSERT INTO `faculty` (`person_id`, `highest_qualification`, `institution`, `specialization`, `years_experience`, `academic_rank`, `supervisor_id`, `intern_start`, `intern_end`) VALUES
(2, 'PhD', NULL, 'Software Engineering', 14, 'Senior Lecturer', NULL, NULL, NULL),
(3, 'BSc/BA', NULL, 'Computer Science', 0, NULL, 2, '2026-08-01', '2027-07-31'),
(6, 'PhD', NULL, 'Mathematics', 9, 'Lecturer', NULL, NULL, NULL);

-- --------------------------------------------------------

--
-- Table structure for table `fees`
--

DROP TABLE IF EXISTS `fees`;
CREATE TABLE `fees` (
  `fee_id` int(11) NOT NULL,
  `student_id` int(11) NOT NULL,
  `term_id` int(11) NOT NULL,
  `description` varchar(100) NOT NULL,
  `amount` decimal(10,2) NOT NULL CHECK (`amount` >= 0),
  `due_date` date DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `fees`
--

INSERT INTO `fees` (`fee_id`, `student_id`, `term_id`, `description`, `amount`, `due_date`) VALUES
(1, 5, 1, 'Tuition', 30000.00, '2026-08-31'),
(2, 5, 1, 'Residence', 8000.00, '2026-08-31'),
(3, 7, 1, 'Tuition', 30000.00, '2026-08-31'),
(4, 7, 1, 'Residence', 8000.00, '2026-08-31'),
(5, 8, 1, 'Tuition', 30000.00, '2026-08-31'),
(6, 8, 1, 'Residence', 8000.00, '2026-08-31'),
(7, 9, 1, 'Tuition', 30000.00, '2026-08-31'),
(8, 9, 1, 'Residence', 8000.00, '2026-08-31'),
(9, 10, 1, 'Tuition', 30000.00, '2026-08-31'),
(10, 10, 1, 'Residence', 8000.00, '2026-08-31'),
(11, 11, 1, 'Tuition', 30000.00, '2026-08-31'),
(12, 11, 1, 'Residence', 8000.00, '2026-08-31'),
(13, 12, 1, 'Tuition', 30000.00, '2026-08-31'),
(14, 12, 1, 'Residence', 8000.00, '2026-08-31'),
(15, 13, 1, 'Tuition', 30000.00, '2026-08-31'),
(16, 13, 1, 'Residence', 8000.00, '2026-08-31'),
(17, 14, 1, 'Tuition', 30000.00, '2026-08-31'),
(18, 14, 1, 'Residence', 8000.00, '2026-08-31'),
(19, 15, 1, 'Tuition', 30000.00, '2026-08-31'),
(20, 15, 1, 'Residence', 8000.00, '2026-08-31');

-- --------------------------------------------------------

--
-- Table structure for table `grade_change_requests`
--

DROP TABLE IF EXISTS `grade_change_requests`;
CREATE TABLE `grade_change_requests` (
  `request_id` int(11) NOT NULL,
  `score_id` int(11) NOT NULL,
  `student_id` int(11) NOT NULL,
  `reason` text NOT NULL,
  `requested_score` decimal(6,2) NOT NULL CHECK (`requested_score` >= 0),
  `status` enum('PENDING','FI_REVIEWED','APPROVED','REJECTED') NOT NULL DEFAULT 'PENDING',
  `fi_reviewer_id` int(11) DEFAULT NULL,
  `fi_comment` text DEFAULT NULL,
  `lecturer_id` int(11) DEFAULT NULL,
  `lecturer_comment` text DEFAULT NULL,
  `old_score` decimal(6,2) DEFAULT NULL,
  `created_at` datetime NOT NULL DEFAULT current_timestamp(),
  `resolved_at` datetime DEFAULT NULL
) ;

--
-- Dumping data for table `grade_change_requests`
--

INSERT INTO `grade_change_requests` (`request_id`, `score_id`, `student_id`, `reason`, `requested_score`, `status`, `fi_reviewer_id`, `fi_comment`, `lecturer_id`, `lecturer_comment`, `old_score`, `created_at`, `resolved_at`) VALUES
(1, 10, 13, 'Question 3 was marked wrong but my answer matches the solution sheet.', 14.00, 'PENDING', NULL, NULL, NULL, NULL, NULL, '2026-12-07 23:37:13', NULL),
(2, 4, 11, 'Part B of question 2 was not marked at all; it is on the last page.', 56.00, 'FI_REVIEWED', 3, 'Checked the script: part B was missed during marking.', NULL, NULL, NULL, '2026-12-07 23:37:13', NULL),
(3, 18, 5, 'The marks for question 5 were added up as 6 instead of 10.', 43.00, 'PENDING', NULL, NULL, NULL, NULL, NULL, '2026-12-07 23:37:13', NULL),
(4, 7, 12, 'I submitted the second part by email before the deadline.', 30.00, 'REJECTED', 3, 'No email submission was received; only part one was on Canvas.', NULL, NULL, NULL, '2026-12-07 23:37:13', '2026-10-20 10:00:00');

-- --------------------------------------------------------

--
-- Table structure for table `grade_scale`
--

DROP TABLE IF EXISTS `grade_scale`;
CREATE TABLE `grade_scale` (
  `letter` varchar(2) NOT NULL,
  `min_percent` decimal(5,2) NOT NULL,
  `max_percent` decimal(5,2) NOT NULL,
  `grade_point` decimal(3,2) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `grade_scale`
--

INSERT INTO `grade_scale` (`letter`, `min_percent`, `max_percent`, `grade_point`) VALUES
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
-- Table structure for table `grading_components`
--

DROP TABLE IF EXISTS `grading_components`;
CREATE TABLE `grading_components` (
  `component_id` int(11) NOT NULL,
  `offering_id` int(11) NOT NULL,
  `type` enum('QUIZ','ASSIGNMENT','PROJECT','MIDTERM','FINAL_EXAM','PARTICIPATION','ATTENDANCE','LAB') NOT NULL,
  `name` varchar(100) NOT NULL,
  `weight_percent` decimal(5,2) NOT NULL CHECK (`weight_percent` > 0 and `weight_percent` <= 100),
  `num_items` int(11) NOT NULL DEFAULT 1 CHECK (`num_items` > 0),
  `drop_lowest` int(11) NOT NULL DEFAULT 0 CHECK (`drop_lowest` >= 0)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `grading_components`
--

INSERT INTO `grading_components` (`component_id`, `offering_id`, `type`, `name`, `weight_percent`, `num_items`, `drop_lowest`) VALUES
(1, 23, 'QUIZ', 'Quizzes', 20.00, 3, 1),
(2, 23, 'ASSIGNMENT', 'Assignments', 20.00, 2, 0),
(3, 23, 'MIDTERM', 'Midterm', 25.00, 1, 0),
(4, 23, 'FINAL_EXAM', 'Final Exam', 35.00, 1, 0),
(5, 24, 'PROJECT', 'Project', 40.00, 1, 0),
(6, 24, 'MIDTERM', 'Midterm', 30.00, 1, 0),
(7, 24, 'FINAL_EXAM', 'Final Exam', 30.00, 1, 0),
(8, 20, 'QUIZ', 'Quizzes', 30.00, 2, 0),
(9, 20, 'MIDTERM', 'Midterm', 30.00, 1, 0),
(10, 20, 'FINAL_EXAM', 'Final Exam', 40.00, 1, 0),
(11, 21, 'ASSIGNMENT', 'Assignments', 40.00, 2, 0),
(12, 21, 'FINAL_EXAM', 'Final Exam', 60.00, 1, 0),
(13, 25, 'QUIZ', 'Quizzes', 20.00, 2, 0),
(14, 25, 'MIDTERM', 'Midterm', 30.00, 1, 0),
(15, 25, 'FINAL_EXAM', 'Final Exam', 50.00, 1, 0),
(16, 26, 'QUIZ', 'Quizzes', 20.00, 2, 0),
(17, 26, 'MIDTERM', 'Midterm', 30.00, 1, 0),
(18, 26, 'FINAL_EXAM', 'Final Exam', 50.00, 1, 0),
(19, 27, 'QUIZ', 'Quizzes', 20.00, 2, 0),
(20, 27, 'MIDTERM', 'Midterm', 30.00, 1, 0),
(21, 27, 'FINAL_EXAM', 'Final Exam', 50.00, 1, 0),
(22, 28, 'QUIZ', 'Quizzes', 20.00, 2, 0),
(23, 28, 'MIDTERM', 'Midterm', 30.00, 1, 0),
(24, 28, 'FINAL_EXAM', 'Final Exam', 50.00, 1, 0),
(25, 29, 'QUIZ', 'Quizzes', 20.00, 2, 0),
(26, 29, 'MIDTERM', 'Midterm', 30.00, 1, 0),
(27, 29, 'FINAL_EXAM', 'Final Exam', 50.00, 1, 0);

-- --------------------------------------------------------

--
-- Table structure for table `offering_interns`
--

DROP TABLE IF EXISTS `offering_interns`;
CREATE TABLE `offering_interns` (
  `offering_id` int(11) NOT NULL,
  `intern_id` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `offering_interns`
--

INSERT INTO `offering_interns` (`offering_id`, `intern_id`) VALUES
(1, 3),
(23, 3),
(24, 3);

-- --------------------------------------------------------

--
-- Table structure for table `payments`
--

DROP TABLE IF EXISTS `payments`;
CREATE TABLE `payments` (
  `payment_id` int(11) NOT NULL,
  `student_id` int(11) NOT NULL,
  `term_id` int(11) NOT NULL,
  `amount` decimal(10,2) NOT NULL CHECK (`amount` > 0),
  `payment_date` date NOT NULL,
  `method` enum('BANK_TRANSFER','MOBILE_MONEY','CARD','CASH') NOT NULL,
  `reference` varchar(50) NOT NULL,
  `recorded_by` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `payments`
--

INSERT INTO `payments` (`payment_id`, `student_id`, `term_id`, `amount`, `payment_date`, `method`, `reference`, `recorded_by`) VALUES
(1, 5, 1, 20000.00, '2026-08-20', 'BANK_TRANSFER', 'BT-2026-0001', 1),
(2, 7, 1, 38000.00, '2026-08-25', 'CARD', 'DEMO-2026-0002', 1),
(3, 8, 1, 38000.00, '2026-08-25', 'CASH', 'DEMO-2026-0003', 1),
(4, 9, 1, 20000.00, '2026-08-25', 'BANK_TRANSFER', 'DEMO-2026-0004', 1),
(5, 10, 1, 38000.00, '2026-08-25', 'MOBILE_MONEY', 'DEMO-2026-0005', 1),
(6, 11, 1, 38000.00, '2026-08-25', 'CARD', 'DEMO-2026-0006', 1),
(7, 12, 1, 15000.00, '2026-08-25', 'CASH', 'DEMO-2026-0007', 1),
(8, 13, 1, 38000.00, '2026-08-25', 'BANK_TRANSFER', 'DEMO-2026-0008', 1),
(9, 14, 1, 38000.00, '2026-08-25', 'MOBILE_MONEY', 'DEMO-2026-0009', 1),
(10, 15, 1, 10000.00, '2026-08-25', 'CARD', 'DEMO-2026-0010', 1);

-- --------------------------------------------------------

--
-- Table structure for table `people`
--

DROP TABLE IF EXISTS `people`;
CREATE TABLE `people` (
  `person_id` int(11) NOT NULL,
  `user_id` int(11) NOT NULL,
  `first_name` varchar(100) NOT NULL,
  `middle_name` varchar(100) DEFAULT NULL,
  `last_name` varchar(100) NOT NULL,
  `date_of_birth` date NOT NULL,
  `gender` enum('MALE','FEMALE','OTHER') NOT NULL,
  `nationality` varchar(60) NOT NULL,
  `national_id` varchar(50) DEFAULT NULL,
  `email` varchar(150) NOT NULL,
  `phone` varchar(30) DEFAULT NULL,
  `address` varchar(255) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `people`
--

INSERT INTO `people` (`person_id`, `user_id`, `first_name`, `middle_name`, `last_name`, `date_of_birth`, `gender`, `nationality`, `national_id`, `email`, `phone`, `address`) VALUES
(1, 1, 'Esi', NULL, 'Owusu', '1985-03-12', 'FEMALE', 'Ghanaian', NULL, 'esi.owusu@uarms.test', '+233 20 000 0001', NULL),
(2, 2, 'Kofi', NULL, 'Mensah', '1980-07-02', 'MALE', 'Ghanaian', NULL, 'kofi.mensah@uarms.test', '+233 20 000 0002', NULL),
(3, 3, 'Ama', NULL, 'Boateng', '2000-11-20', 'FEMALE', 'Ghanaian', NULL, 'ama.boateng@uarms.test', '+233 20 000 0003', NULL),
(4, 4, 'Yaw', NULL, 'Asante', '1978-01-30', 'MALE', 'Ghanaian', NULL, 'yaw.asante@uarms.test', '+233 20 000 0004', NULL),
(5, 5, 'Kwame', NULL, 'Darko', '2007-05-15', 'MALE', 'Ghanaian', NULL, 'kwame.darko@uarms.test', '+233 20 000 0005', NULL),
(6, 6, 'Grace', NULL, 'Adjei', '1983-04-09', 'FEMALE', 'Ghanaian', NULL, 'grace.adjei@uarms.test', '+233 20 000 0006', NULL),
(7, 7, 'Abena', NULL, 'Mensah', '2004-02-11', 'FEMALE', 'Ghanaian', NULL, 'abena.mensah@uarms.test', '+233 24 000 0007', NULL),
(8, 8, 'Kojo', NULL, 'Asare', '2003-09-27', 'MALE', 'Ghanaian', NULL, 'kojo.asare@uarms.test', '+233 24 000 0008', NULL),
(9, 9, 'Efua', NULL, 'Ansah', '2004-06-03', 'FEMALE', 'Ghanaian', NULL, 'efua.ansah@uarms.test', '+233 24 000 0009', NULL),
(10, 10, 'Yaw', NULL, 'Boakye', '2003-12-19', 'MALE', 'Ghanaian', NULL, 'yaw.boakye@uarms.test', '+233 24 000 0010', NULL),
(11, 11, 'Nana', NULL, 'Owusu', '2005-03-22', 'FEMALE', 'Ghanaian', NULL, 'nana.owusu@uarms.test', '+233 24 000 0011', NULL),
(12, 12, 'Selorm', NULL, 'Agbeko', '2005-07-30', 'MALE', 'Ghanaian', NULL, 'selorm.agbeko@uarms.test', '+233 24 000 0012', NULL),
(13, 13, 'Fiifi', NULL, 'Quansah', '2005-01-14', 'MALE', 'Ghanaian', NULL, 'fiifi.quansah@uarms.test', '+233 24 000 0013', NULL),
(14, 14, 'Akosua', NULL, 'Frimpong', '2007-10-05', 'FEMALE', 'Ghanaian', NULL, 'akosua.frimpong@uarms.test', '+233 24 000 0014', NULL),
(15, 15, 'Michael', NULL, 'Tetteh', '2007-08-21', 'MALE', 'Ghanaian', NULL, 'michael.tetteh@uarms.test', '+233 24 000 0015', NULL);

-- --------------------------------------------------------

--
-- Table structure for table `programmes`
--

DROP TABLE IF EXISTS `programmes`;
CREATE TABLE `programmes` (
  `programme_id` int(11) NOT NULL,
  `department_id` int(11) NOT NULL,
  `code` varchar(20) NOT NULL,
  `name` varchar(200) NOT NULL,
  `degree_type` enum('BSc','BA','MSc','MA','PhD') NOT NULL,
  `duration_years` int(11) NOT NULL DEFAULT 4,
  `credits_required` decimal(5,1) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `programmes`
--

INSERT INTO `programmes` (`programme_id`, `department_id`, `code`, `name`, `degree_type`, `duration_years`, `credits_required`) VALUES
(1, 1, 'BSc-CS', 'BSc Computer Science', 'BSc', 4, 12.0),
(2, 1, 'BSc-MIS', 'BSc Management Information Systems', 'BSc', 4, 12.0),
(3, 3, 'BSc-BA', 'BSc Business Administration', 'BSc', 4, 12.0);

-- --------------------------------------------------------

--
-- Table structure for table `programme_core_courses`
--

DROP TABLE IF EXISTS `programme_core_courses`;
CREATE TABLE `programme_core_courses` (
  `programme_id` int(11) NOT NULL,
  `course_id` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `programme_core_courses`
--

INSERT INTO `programme_core_courses` (`programme_id`, `course_id`) VALUES
(1, 1),
(1, 2),
(1, 3),
(1, 9),
(2, 5),
(2, 14);

-- --------------------------------------------------------

--
-- Table structure for table `staff`
--

DROP TABLE IF EXISTS `staff`;
CREATE TABLE `staff` (
  `person_id` int(11) NOT NULL,
  `staff_id` varchar(20) NOT NULL,
  `department_id` int(11) DEFAULT NULL,
  `job_title` varchar(100) NOT NULL,
  `hire_date` date NOT NULL,
  `employment_type` enum('FULL_TIME','PART_TIME','CONTRACT') NOT NULL DEFAULT 'FULL_TIME',
  `office_location` varchar(100) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `staff`
--

INSERT INTO `staff` (`person_id`, `staff_id`, `department_id`, `job_title`, `hire_date`, `employment_type`, `office_location`) VALUES
(1, 'ST-0001', NULL, 'Registrar', '2015-08-01', 'FULL_TIME', NULL),
(2, 'ST-0002', 1, 'Lecturer', '2012-08-01', 'FULL_TIME', NULL),
(3, 'ST-0003', 1, 'Faculty Intern', '2026-08-01', 'FULL_TIME', NULL),
(4, 'ST-0004', NULL, 'Student Counselor', '2018-08-01', 'FULL_TIME', NULL),
(6, 'ST-0005', 1, 'Lecturer', '2019-08-01', 'FULL_TIME', NULL);

-- --------------------------------------------------------

--
-- Table structure for table `students`
--

DROP TABLE IF EXISTS `students`;
CREATE TABLE `students` (
  `person_id` int(11) NOT NULL,
  `student_id` varchar(20) NOT NULL,
  `programme_id` int(11) NOT NULL,
  `admission_date` date NOT NULL,
  `year_group` int(11) NOT NULL,
  `current_level` smallint(6) NOT NULL DEFAULT 100,
  `status` enum('ACTIVE','SUSPENDED','WITHDRAWN','GRADUATED') NOT NULL DEFAULT 'ACTIVE',
  `previous_school` varchar(200) DEFAULT NULL,
  `entry_qualification` enum('WASSCE','A-Level','IB','Other') DEFAULT NULL,
  `entry_aggregate` varchar(20) DEFAULT NULL,
  `emergency_name` varchar(150) DEFAULT NULL,
  `emergency_phone` varchar(30) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `students`
--

INSERT INTO `students` (`person_id`, `student_id`, `programme_id`, `admission_date`, `year_group`, `current_level`, `status`, `previous_school`, `entry_qualification`, `entry_aggregate`, `emergency_name`, `emergency_phone`) VALUES
(5, '10582030', 1, '2026-08-17', 2030, 100, 'ACTIVE', NULL, 'WASSCE', NULL, NULL, NULL),
(7, '10582031', 1, '2023-08-14', 2027, 400, 'ACTIVE', NULL, 'WASSCE', NULL, NULL, NULL),
(8, '10582032', 1, '2023-08-14', 2027, 400, 'ACTIVE', NULL, 'WASSCE', NULL, NULL, NULL),
(9, '10582033', 1, '2023-08-14', 2027, 400, 'ACTIVE', NULL, 'WASSCE', NULL, NULL, NULL),
(10, '10582034', 2, '2023-08-14', 2027, 400, 'ACTIVE', NULL, 'WASSCE', NULL, NULL, NULL),
(11, '10582035', 1, '2025-08-18', 2029, 200, 'ACTIVE', NULL, 'WASSCE', NULL, NULL, NULL),
(12, '10582036', 1, '2025-08-18', 2029, 200, 'ACTIVE', NULL, 'WASSCE', NULL, NULL, NULL),
(13, '10582037', 2, '2025-08-18', 2029, 200, 'ACTIVE', NULL, 'WASSCE', NULL, NULL, NULL),
(14, '10582038', 1, '2026-08-17', 2030, 100, 'ACTIVE', NULL, 'WASSCE', NULL, NULL, NULL),
(15, '10582039', 1, '2026-08-17', 2030, 100, 'ACTIVE', NULL, 'WASSCE', NULL, NULL, NULL);

-- --------------------------------------------------------

--
-- Table structure for table `terms`
--

DROP TABLE IF EXISTS `terms`;
CREATE TABLE `terms` (
  `term_id` int(11) NOT NULL,
  `academic_year` varchar(9) NOT NULL,
  `term_type` enum('FALL','SPRING','SUMMER') NOT NULL,
  `start_date` date NOT NULL,
  `end_date` date NOT NULL,
  `reg_open` date NOT NULL,
  `reg_close` date NOT NULL,
  `is_current` tinyint(1) NOT NULL DEFAULT 0
) ;

--
-- Dumping data for table `terms`
--

INSERT INTO `terms` (`term_id`, `academic_year`, `term_type`, `start_date`, `end_date`, `reg_open`, `reg_close`, `is_current`) VALUES
(1, '2026/2027', 'FALL', '2026-08-24', '2026-12-18', '2026-08-10', '2026-08-28', 0),
(2, '2026/2027', 'SPRING', '2027-01-18', '2027-05-14', '2026-12-01', '2027-01-22', 1),
(3, '2024/2025', 'FALL', '2024-08-26', '2024-12-13', '2024-08-12', '2024-08-30', 0),
(4, '2024/2025', 'SPRING', '2025-01-20', '2025-05-16', '2025-01-06', '2025-01-24', 0),
(5, '2025/2026', 'FALL', '2025-08-25', '2025-12-12', '2025-08-11', '2025-08-29', 0),
(6, '2025/2026', 'SPRING', '2026-01-19', '2026-05-15', '2026-01-05', '2026-01-23', 0);

-- --------------------------------------------------------

--
-- Table structure for table `users`
--

DROP TABLE IF EXISTS `users`;
CREATE TABLE `users` (
  `user_id` int(11) NOT NULL,
  `username` varchar(50) NOT NULL,
  `password_hash` char(64) NOT NULL,
  `salt` char(32) NOT NULL,
  `role` enum('STUDENT','LECTURER','FACULTY_INTERN','COUNSELOR','ADMIN') NOT NULL,
  `is_active` tinyint(1) NOT NULL DEFAULT 1,
  `failed_attempts` int(11) NOT NULL DEFAULT 0,
  `must_change_password` tinyint(1) NOT NULL DEFAULT 1,
  `last_login` datetime DEFAULT NULL,
  `created_at` datetime NOT NULL DEFAULT current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `users`
--

INSERT INTO `users` (`user_id`, `username`, `password_hash`, `salt`, `role`, `is_active`, `failed_attempts`, `must_change_password`, `last_login`, `created_at`) VALUES
(1, 'admin', '1affa31e0a6cc7cbb544486f0e910232c5d3de7ff6b76cb2646f8fb1b65052cc', 'a1b2c3d4e5f6a7b8c9d0e1f2a3b4c5d6', 'ADMIN', 1, 0, 0, '2026-12-09 01:35:31', '2026-12-07 20:13:55'),
(2, 'lecturer', 'd8ec10ea6ed86cebd845ab717fab66143669088c9d1cc70d993dd0fea2280137', 'b2c3d4e5f6a7b8c9d0e1f2a3b4c5d6e7', 'LECTURER', 1, 0, 0, NULL, '2026-12-07 20:13:55'),
(3, 'fi', 'f3bb038bd2d5af32823e0dc497dd0ee8d592c54b2203ffc829111860ee96eb95', 'c3d4e5f6a7b8c9d0e1f2a3b4c5d6e7f8', 'FACULTY_INTERN', 1, 0, 0, '2026-12-07 22:22:13', '2026-12-07 20:13:55'),
(4, 'counselor', '6b5d05a4dedbd6c0532f75b11d4bcd06e656b1e0c496152ec98e47c0334f47ed', 'd4e5f6a7b8c9d0e1f2a3b4c5d6e7f8a9', 'COUNSELOR', 1, 0, 0, NULL, '2026-12-07 20:13:55'),
(5, '10582030', 'b0eff8ae32a56b2953905ac9f394433bbebac5960971d17e1abe430c3175e97c', 'e5f6a7b8c9d0e1f2a3b4c5d6e7f8a9b0', 'STUDENT', 1, 0, 0, '2026-12-07 21:29:54', '2026-12-07 20:13:55'),
(6, 'grace.adjei', '84d66845b0594f140fcbf1ee104197cf816dd4ebe52bbbe0f45add0efab99711', '06f0e1d2c3b4a5968778695a4b3c2d1e', 'LECTURER', 1, 0, 0, NULL, '2026-12-07 23:37:13'),
(7, '10582031', '23931c9ac655864cbbe2c949cf60f6b219314f25100e54b9c8b747cb61bff18d', '07a9b8c7d6e5f4a3b2c1d0e9f8a7b6c5', 'STUDENT', 1, 0, 0, NULL, '2026-12-07 23:37:13'),
(8, '10582032', 'ddf033985f81846a8d3da9580a437868f5cab92e5c35dc1471199a9229cb596d', '08a9b8c7d6e5f4a3b2c1d0e9f8a7b6c5', 'STUDENT', 1, 0, 0, NULL, '2026-12-07 23:37:13'),
(9, '10582033', 'daa726e9268293a77af307462eec7a41d815e90a66a8a87ad5be8686c637ef20', '09a9b8c7d6e5f4a3b2c1d0e9f8a7b6c5', 'STUDENT', 1, 0, 0, NULL, '2026-12-07 23:37:13'),
(10, '10582034', '24c0a3920981f82b8d913218498a7da2bef98d13dbd1a6f44f201b09a5f992fa', '10a9b8c7d6e5f4a3b2c1d0e9f8a7b6c5', 'STUDENT', 1, 0, 0, NULL, '2026-12-07 23:37:13'),
(11, '10582035', '50ca0263c4572ad1bcebf02712fd6d786b11cabece79839b8d0f1b58eff3e2ce', '11a9b8c7d6e5f4a3b2c1d0e9f8a7b6c5', 'STUDENT', 1, 0, 0, NULL, '2026-12-07 23:37:13'),
(12, '10582036', 'ec7a63e56a2976b07b5a408f865fcd3fb220328b0ef09635608b9d5d126b2900', '12a9b8c7d6e5f4a3b2c1d0e9f8a7b6c5', 'STUDENT', 1, 0, 0, NULL, '2026-12-07 23:37:13'),
(13, '10582037', '8b05893cee13fd2923cea06b3cf1a2b5b01bff0c24431f8346e57b14528a6ad0', '13a9b8c7d6e5f4a3b2c1d0e9f8a7b6c5', 'STUDENT', 1, 0, 0, NULL, '2026-12-07 23:37:13'),
(14, '10582038', 'f4655fa80b1397686fe481be9d6bef5d9bd31834c8388e40e1ba11a8012fdeaf', '14a9b8c7d6e5f4a3b2c1d0e9f8a7b6c5', 'STUDENT', 1, 0, 0, NULL, '2026-12-07 23:37:13'),
(15, '10582039', '00fdf3c1d701a5940218d97b0b969b75761cb3d658ef4903e88d652e49100671', '15a9b8c7d6e5f4a3b2c1d0e9f8a7b6c5', 'STUDENT', 1, 0, 0, NULL, '2026-12-07 23:37:13');

-- --------------------------------------------------------

--
-- Stand-in structure for view `v_fee_balance`
-- (See below for the actual view)
--
DROP VIEW IF EXISTS `v_fee_balance`;
CREATE TABLE `v_fee_balance` (
`person_id` int(11)
,`student_id` varchar(20)
,`billed` decimal(32,2)
,`paid` decimal(32,2)
,`balance` decimal(33,2)
);

-- --------------------------------------------------------

--
-- Stand-in structure for view `v_graduation_status`
-- (See below for the actual view)
--
DROP VIEW IF EXISTS `v_graduation_status`;
CREATE TABLE `v_graduation_status` (
`person_id` int(11)
,`student_id` varchar(20)
,`full_name` varchar(201)
,`programme_id` int(11)
,`programme` varchar(200)
,`year_group` int(11)
,`cgpa` decimal(29,2)
,`credits_earned` decimal(25,1)
,`credits_required` decimal(5,1)
,`balance` decimal(33,2)
,`core_missing` bigint(21)
,`degree_class` varchar(18)
);

-- --------------------------------------------------------

--
-- Stand-in structure for view `v_student_cgpa`
-- (See below for the actual view)
--
DROP VIEW IF EXISTS `v_student_cgpa`;
CREATE TABLE `v_student_cgpa` (
`person_id` int(11)
,`student_id` varchar(20)
,`credits_earned` decimal(25,1)
,`cgpa` decimal(29,2)
);

-- --------------------------------------------------------

--
-- Stand-in structure for view `v_transcript`
-- (See below for the actual view)
--
DROP VIEW IF EXISTS `v_transcript`;
CREATE TABLE `v_transcript` (
`person_id` int(11)
,`student_id` varchar(20)
,`term_id` int(11)
,`academic_year` varchar(9)
,`term_type` enum('FALL','SPRING','SUMMER')
,`start_date` date
,`course_id` int(11)
,`course_code` varchar(10)
,`title` varchar(300)
,`credits` decimal(3,1)
,`final_percentage` decimal(5,2)
,`letter_grade` varchar(2)
,`grade_point` decimal(3,2)
);

-- --------------------------------------------------------

--
-- Structure for view `v_fee_balance`
--
DROP TABLE IF EXISTS `v_fee_balance`;

DROP VIEW IF EXISTS `v_fee_balance`;
CREATE ALGORITHM=UNDEFINED DEFINER=`root`@`localhost` SQL SECURITY DEFINER VIEW `v_fee_balance`  AS SELECT `s`.`person_id` AS `person_id`, `s`.`student_id` AS `student_id`, coalesce((select sum(`f`.`amount`) from `fees` `f` where `f`.`student_id` = `s`.`person_id`),0) AS `billed`, coalesce((select sum(`p`.`amount`) from `payments` `p` where `p`.`student_id` = `s`.`person_id`),0) AS `paid`, coalesce((select sum(`f`.`amount`) from `fees` `f` where `f`.`student_id` = `s`.`person_id`),0) - coalesce((select sum(`p`.`amount`) from `payments` `p` where `p`.`student_id` = `s`.`person_id`),0) AS `balance` FROM `students` AS `s` ;

-- --------------------------------------------------------

--
-- Structure for view `v_graduation_status`
--
DROP TABLE IF EXISTS `v_graduation_status`;

DROP VIEW IF EXISTS `v_graduation_status`;
CREATE ALGORITHM=UNDEFINED DEFINER=`root`@`localhost` SQL SECURITY DEFINER VIEW `v_graduation_status`  AS SELECT `s`.`person_id` AS `person_id`, `s`.`student_id` AS `student_id`, concat(`p`.`first_name`,' ',`p`.`last_name`) AS `full_name`, `pr`.`programme_id` AS `programme_id`, `pr`.`name` AS `programme`, `s`.`year_group` AS `year_group`, `g`.`cgpa` AS `cgpa`, `g`.`credits_earned` AS `credits_earned`, `pr`.`credits_required` AS `credits_required`, `b`.`balance` AS `balance`, (select count(0) from `programme_core_courses` `pc` where `pc`.`programme_id` = `pr`.`programme_id` and !exists(select 1 from `v_transcript` `v` where `v`.`person_id` = `s`.`person_id` and `v`.`course_id` = `pc`.`course_id` and `v`.`grade_point` > 0 limit 1)) AS `core_missing`, CASE WHEN `g`.`cgpa` >= 3.60 THEN 'First Class' WHEN `g`.`cgpa` >= 3.00 THEN 'Second Class Upper' WHEN `g`.`cgpa` >= 2.50 THEN 'Second Class Lower' WHEN `g`.`cgpa` >= 2.00 THEN 'Third Class' WHEN `g`.`cgpa` >= 1.50 THEN 'Pass' ELSE 'Fail' END AS `degree_class` FROM ((((`students` `s` join `people` `p` on(`p`.`person_id` = `s`.`person_id`)) join `programmes` `pr` on(`pr`.`programme_id` = `s`.`programme_id`)) join `v_student_cgpa` `g` on(`g`.`person_id` = `s`.`person_id`)) join `v_fee_balance` `b` on(`b`.`person_id` = `s`.`person_id`)) WHERE `s`.`status` in ('ACTIVE','GRADUATED') ;

-- --------------------------------------------------------

--
-- Structure for view `v_student_cgpa`
--
DROP TABLE IF EXISTS `v_student_cgpa`;

DROP VIEW IF EXISTS `v_student_cgpa`;
CREATE ALGORITHM=UNDEFINED DEFINER=`root`@`localhost` SQL SECURITY DEFINER VIEW `v_student_cgpa`  AS SELECT `s`.`person_id` AS `person_id`, `s`.`student_id` AS `student_id`, coalesce(sum(case when `v`.`grade_point` > 0 then `v`.`credits` end),0) AS `credits_earned`, round(coalesce(sum(`v`.`grade_point` * `v`.`credits`) / sum(`v`.`credits`),0),2) AS `cgpa` FROM (`students` `s` left join `v_transcript` `v` on(`v`.`person_id` = `s`.`person_id`)) GROUP BY `s`.`person_id`, `s`.`student_id` ;

-- --------------------------------------------------------

--
-- Structure for view `v_transcript`
--
DROP TABLE IF EXISTS `v_transcript`;

DROP VIEW IF EXISTS `v_transcript`;
CREATE ALGORITHM=UNDEFINED DEFINER=`root`@`localhost` SQL SECURITY DEFINER VIEW `v_transcript`  AS SELECT `s`.`person_id` AS `person_id`, `s`.`student_id` AS `student_id`, `t`.`term_id` AS `term_id`, `t`.`academic_year` AS `academic_year`, `t`.`term_type` AS `term_type`, `t`.`start_date` AS `start_date`, `c`.`course_id` AS `course_id`, `c`.`course_code` AS `course_code`, `c`.`title` AS `title`, `c`.`credits` AS `credits`, `e`.`final_percentage` AS `final_percentage`, `e`.`letter_grade` AS `letter_grade`, `e`.`grade_point` AS `grade_point` FROM ((((`enrollments` `e` join `students` `s` on(`s`.`person_id` = `e`.`student_id`)) join `course_offerings` `o` on(`o`.`offering_id` = `e`.`offering_id`)) join `courses` `c` on(`c`.`course_id` = `o`.`course_id`)) join `terms` `t` on(`t`.`term_id` = `o`.`term_id`)) WHERE `e`.`status` = 'COMPLETED' ;

--
-- Indexes for dumped tables
--

--
-- Indexes for table `admin_staff`
--
ALTER TABLE `admin_staff`
  ADD PRIMARY KEY (`person_id`);

--
-- Indexes for table `assessments`
--
ALTER TABLE `assessments`
  ADD PRIMARY KEY (`assessment_id`),
  ADD KEY `fk_ass_comp` (`component_id`);

--
-- Indexes for table `assessment_scores`
--
ALTER TABLE `assessment_scores`
  ADD PRIMARY KEY (`score_id`),
  ADD UNIQUE KEY `uq_score` (`enrollment_id`,`assessment_id`),
  ADD KEY `fk_sc_ass` (`assessment_id`),
  ADD KEY `fk_sc_by` (`graded_by`);

--
-- Indexes for table `attendance`
--
ALTER TABLE `attendance`
  ADD PRIMARY KEY (`attendance_id`),
  ADD UNIQUE KEY `uq_att` (`enrollment_id`,`session_date`),
  ADD KEY `fk_att_by` (`recorded_by`);

--
-- Indexes for table `courses`
--
ALTER TABLE `courses`
  ADD PRIMARY KEY (`course_id`),
  ADD UNIQUE KEY `course_code` (`course_code`),
  ADD KEY `fk_course_dept` (`department_id`);

--
-- Indexes for table `course_offerings`
--
ALTER TABLE `course_offerings`
  ADD PRIMARY KEY (`offering_id`),
  ADD UNIQUE KEY `uq_offering` (`course_id`,`term_id`,`section`),
  ADD KEY `fk_off_term` (`term_id`),
  ADD KEY `fk_off_lecturer` (`lecturer_id`);

--
-- Indexes for table `course_prerequisites`
--
ALTER TABLE `course_prerequisites`
  ADD PRIMARY KEY (`course_id`,`prereq_course_id`),
  ADD KEY `fk_prereq_req` (`prereq_course_id`);

--
-- Indexes for table `departments`
--
ALTER TABLE `departments`
  ADD PRIMARY KEY (`department_id`),
  ADD UNIQUE KEY `code` (`code`),
  ADD KEY `fk_dept_head` (`head_person_id`);

--
-- Indexes for table `enrollments`
--
ALTER TABLE `enrollments`
  ADD PRIMARY KEY (`enrollment_id`),
  ADD UNIQUE KEY `uq_enrol` (`student_id`,`offering_id`),
  ADD KEY `idx_enr_offering` (`offering_id`,`status`);

--
-- Indexes for table `faculty`
--
ALTER TABLE `faculty`
  ADD PRIMARY KEY (`person_id`),
  ADD KEY `fk_fac_super` (`supervisor_id`);

--
-- Indexes for table `fees`
--
ALTER TABLE `fees`
  ADD PRIMARY KEY (`fee_id`),
  ADD KEY `fk_fee_term` (`term_id`),
  ADD KEY `idx_fee_student_term` (`student_id`,`term_id`);

--
-- Indexes for table `grade_change_requests`
--
ALTER TABLE `grade_change_requests`
  ADD PRIMARY KEY (`request_id`),
  ADD KEY `fk_gcr_score` (`score_id`),
  ADD KEY `fk_gcr_student` (`student_id`),
  ADD KEY `fk_gcr_fi` (`fi_reviewer_id`),
  ADD KEY `fk_gcr_lec` (`lecturer_id`);

--
-- Indexes for table `grade_scale`
--
ALTER TABLE `grade_scale`
  ADD PRIMARY KEY (`letter`);

--
-- Indexes for table `grading_components`
--
ALTER TABLE `grading_components`
  ADD PRIMARY KEY (`component_id`),
  ADD KEY `fk_comp_off` (`offering_id`);

--
-- Indexes for table `offering_interns`
--
ALTER TABLE `offering_interns`
  ADD PRIMARY KEY (`offering_id`,`intern_id`),
  ADD KEY `fk_oi_intern` (`intern_id`);

--
-- Indexes for table `payments`
--
ALTER TABLE `payments`
  ADD PRIMARY KEY (`payment_id`),
  ADD UNIQUE KEY `reference` (`reference`),
  ADD KEY `fk_pay_term` (`term_id`),
  ADD KEY `fk_pay_admin` (`recorded_by`),
  ADD KEY `idx_pay_student_term` (`student_id`,`term_id`);

--
-- Indexes for table `people`
--
ALTER TABLE `people`
  ADD PRIMARY KEY (`person_id`),
  ADD UNIQUE KEY `user_id` (`user_id`),
  ADD UNIQUE KEY `email` (`email`),
  ADD KEY `idx_people_name` (`last_name`,`first_name`);

--
-- Indexes for table `programmes`
--
ALTER TABLE `programmes`
  ADD PRIMARY KEY (`programme_id`),
  ADD UNIQUE KEY `code` (`code`),
  ADD KEY `fk_prog_dept` (`department_id`);

--
-- Indexes for table `programme_core_courses`
--
ALTER TABLE `programme_core_courses`
  ADD PRIMARY KEY (`programme_id`,`course_id`),
  ADD KEY `fk_core_course` (`course_id`);

--
-- Indexes for table `staff`
--
ALTER TABLE `staff`
  ADD PRIMARY KEY (`person_id`),
  ADD UNIQUE KEY `staff_id` (`staff_id`),
  ADD KEY `fk_staff_dept` (`department_id`);

--
-- Indexes for table `students`
--
ALTER TABLE `students`
  ADD PRIMARY KEY (`person_id`),
  ADD UNIQUE KEY `student_id` (`student_id`),
  ADD KEY `idx_student_prog` (`programme_id`,`status`);

--
-- Indexes for table `terms`
--
ALTER TABLE `terms`
  ADD PRIMARY KEY (`term_id`),
  ADD UNIQUE KEY `uq_term` (`academic_year`,`term_type`);

--
-- Indexes for table `users`
--
ALTER TABLE `users`
  ADD PRIMARY KEY (`user_id`),
  ADD UNIQUE KEY `username` (`username`);

--
-- AUTO_INCREMENT for dumped tables
--

--
-- AUTO_INCREMENT for table `assessments`
--
ALTER TABLE `assessments`
  MODIFY `assessment_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=10;

--
-- AUTO_INCREMENT for table `assessment_scores`
--
ALTER TABLE `assessment_scores`
  MODIFY `score_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=28;

--
-- AUTO_INCREMENT for table `attendance`
--
ALTER TABLE `attendance`
  MODIFY `attendance_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=28;

--
-- AUTO_INCREMENT for table `courses`
--
ALTER TABLE `courses`
  MODIFY `course_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=17;

--
-- AUTO_INCREMENT for table `course_offerings`
--
ALTER TABLE `course_offerings`
  MODIFY `offering_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=30;

--
-- AUTO_INCREMENT for table `departments`
--
ALTER TABLE `departments`
  MODIFY `department_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=4;

--
-- AUTO_INCREMENT for table `enrollments`
--
ALTER TABLE `enrollments`
  MODIFY `enrollment_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=79;

--
-- AUTO_INCREMENT for table `fees`
--
ALTER TABLE `fees`
  MODIFY `fee_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=21;

--
-- AUTO_INCREMENT for table `grade_change_requests`
--
ALTER TABLE `grade_change_requests`
  MODIFY `request_id` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `grading_components`
--
ALTER TABLE `grading_components`
  MODIFY `component_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=28;

--
-- AUTO_INCREMENT for table `payments`
--
ALTER TABLE `payments`
  MODIFY `payment_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=11;

--
-- AUTO_INCREMENT for table `people`
--
ALTER TABLE `people`
  MODIFY `person_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=16;

--
-- AUTO_INCREMENT for table `programmes`
--
ALTER TABLE `programmes`
  MODIFY `programme_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=4;

--
-- AUTO_INCREMENT for table `terms`
--
ALTER TABLE `terms`
  MODIFY `term_id` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `users`
--
ALTER TABLE `users`
  MODIFY `user_id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=16;

--
-- Constraints for dumped tables
--

--
-- Constraints for table `admin_staff`
--
ALTER TABLE `admin_staff`
  ADD CONSTRAINT `fk_admin_staff` FOREIGN KEY (`person_id`) REFERENCES `staff` (`person_id`) ON DELETE CASCADE;

--
-- Constraints for table `assessments`
--
ALTER TABLE `assessments`
  ADD CONSTRAINT `fk_ass_comp` FOREIGN KEY (`component_id`) REFERENCES `grading_components` (`component_id`);

--
-- Constraints for table `assessment_scores`
--
ALTER TABLE `assessment_scores`
  ADD CONSTRAINT `fk_sc_ass` FOREIGN KEY (`assessment_id`) REFERENCES `assessments` (`assessment_id`),
  ADD CONSTRAINT `fk_sc_by` FOREIGN KEY (`graded_by`) REFERENCES `faculty` (`person_id`),
  ADD CONSTRAINT `fk_sc_enr` FOREIGN KEY (`enrollment_id`) REFERENCES `enrollments` (`enrollment_id`);

--
-- Constraints for table `attendance`
--
ALTER TABLE `attendance`
  ADD CONSTRAINT `fk_att_by` FOREIGN KEY (`recorded_by`) REFERENCES `faculty` (`person_id`),
  ADD CONSTRAINT `fk_att_enr` FOREIGN KEY (`enrollment_id`) REFERENCES `enrollments` (`enrollment_id`);

--
-- Constraints for table `courses`
--
ALTER TABLE `courses`
  ADD CONSTRAINT `fk_course_dept` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`);

--
-- Constraints for table `course_offerings`
--
ALTER TABLE `course_offerings`
  ADD CONSTRAINT `fk_off_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`course_id`),
  ADD CONSTRAINT `fk_off_lecturer` FOREIGN KEY (`lecturer_id`) REFERENCES `faculty` (`person_id`),
  ADD CONSTRAINT `fk_off_term` FOREIGN KEY (`term_id`) REFERENCES `terms` (`term_id`);

--
-- Constraints for table `course_prerequisites`
--
ALTER TABLE `course_prerequisites`
  ADD CONSTRAINT `fk_prereq_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`course_id`) ON DELETE CASCADE,
  ADD CONSTRAINT `fk_prereq_req` FOREIGN KEY (`prereq_course_id`) REFERENCES `courses` (`course_id`) ON DELETE CASCADE;

--
-- Constraints for table `departments`
--
ALTER TABLE `departments`
  ADD CONSTRAINT `fk_dept_head` FOREIGN KEY (`head_person_id`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL;

--
-- Constraints for table `enrollments`
--
ALTER TABLE `enrollments`
  ADD CONSTRAINT `fk_enr_offering` FOREIGN KEY (`offering_id`) REFERENCES `course_offerings` (`offering_id`),
  ADD CONSTRAINT `fk_enr_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`person_id`);

--
-- Constraints for table `faculty`
--
ALTER TABLE `faculty`
  ADD CONSTRAINT `fk_fac_staff` FOREIGN KEY (`person_id`) REFERENCES `staff` (`person_id`) ON DELETE CASCADE,
  ADD CONSTRAINT `fk_fac_super` FOREIGN KEY (`supervisor_id`) REFERENCES `faculty` (`person_id`) ON DELETE SET NULL;

--
-- Constraints for table `fees`
--
ALTER TABLE `fees`
  ADD CONSTRAINT `fk_fee_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`person_id`),
  ADD CONSTRAINT `fk_fee_term` FOREIGN KEY (`term_id`) REFERENCES `terms` (`term_id`);

--
-- Constraints for table `grade_change_requests`
--
ALTER TABLE `grade_change_requests`
  ADD CONSTRAINT `fk_gcr_fi` FOREIGN KEY (`fi_reviewer_id`) REFERENCES `faculty` (`person_id`),
  ADD CONSTRAINT `fk_gcr_lec` FOREIGN KEY (`lecturer_id`) REFERENCES `faculty` (`person_id`),
  ADD CONSTRAINT `fk_gcr_score` FOREIGN KEY (`score_id`) REFERENCES `assessment_scores` (`score_id`),
  ADD CONSTRAINT `fk_gcr_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`person_id`);

--
-- Constraints for table `grading_components`
--
ALTER TABLE `grading_components`
  ADD CONSTRAINT `fk_comp_off` FOREIGN KEY (`offering_id`) REFERENCES `course_offerings` (`offering_id`);

--
-- Constraints for table `offering_interns`
--
ALTER TABLE `offering_interns`
  ADD CONSTRAINT `fk_oi_intern` FOREIGN KEY (`intern_id`) REFERENCES `faculty` (`person_id`) ON DELETE CASCADE,
  ADD CONSTRAINT `fk_oi_off` FOREIGN KEY (`offering_id`) REFERENCES `course_offerings` (`offering_id`) ON DELETE CASCADE;

--
-- Constraints for table `payments`
--
ALTER TABLE `payments`
  ADD CONSTRAINT `fk_pay_admin` FOREIGN KEY (`recorded_by`) REFERENCES `admin_staff` (`person_id`),
  ADD CONSTRAINT `fk_pay_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`person_id`),
  ADD CONSTRAINT `fk_pay_term` FOREIGN KEY (`term_id`) REFERENCES `terms` (`term_id`);

--
-- Constraints for table `people`
--
ALTER TABLE `people`
  ADD CONSTRAINT `fk_people_user` FOREIGN KEY (`user_id`) REFERENCES `users` (`user_id`) ON DELETE CASCADE;

--
-- Constraints for table `programmes`
--
ALTER TABLE `programmes`
  ADD CONSTRAINT `fk_prog_dept` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`);

--
-- Constraints for table `programme_core_courses`
--
ALTER TABLE `programme_core_courses`
  ADD CONSTRAINT `fk_core_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`course_id`),
  ADD CONSTRAINT `fk_core_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`programme_id`) ON DELETE CASCADE;

--
-- Constraints for table `staff`
--
ALTER TABLE `staff`
  ADD CONSTRAINT `fk_staff_dept` FOREIGN KEY (`department_id`) REFERENCES `departments` (`department_id`),
  ADD CONSTRAINT `fk_staff_person` FOREIGN KEY (`person_id`) REFERENCES `people` (`person_id`) ON DELETE CASCADE;

--
-- Constraints for table `students`
--
ALTER TABLE `students`
  ADD CONSTRAINT `fk_student_person` FOREIGN KEY (`person_id`) REFERENCES `people` (`person_id`) ON DELETE CASCADE,
  ADD CONSTRAINT `fk_student_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`programme_id`);
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
