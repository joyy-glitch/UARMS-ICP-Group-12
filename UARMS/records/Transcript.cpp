#include "records/Transcript.h"
#include "common/DBConnection.h"
#include <mysql/jdbc.h>
#include <iostream>
#include <iomanip>
#include <memory>

Transcript::Transcript() {
    studentId = 0;
    studentName = "";
    programmeName = "";
}

bool Transcript::load(int studentId) {
    this->studentId = studentId;
    lines.clear();

    try {
        sql::Connection* con = DBConnection::get();

        // 1. The student's name and programme
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "SELECT p.first_name, p.last_name, pr.programme_name "
            "FROM students s "
            "JOIN persons p ON p.person_id = s.person_id "
            "JOIN programmes pr ON pr.programme_id = s.programme_id "
            "WHERE s.person_id = ?"));
        ps->setInt(1, studentId);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        if (!rs->next()) {
            return false;
        }
        std::string firstName = rs->getString("first_name");
        std::string lastName = rs->getString("last_name");
        studentName = firstName + " " + lastName;
        programmeName = rs->getString("programme_name");

        // 2. Every graded course, oldest semester first
        std::unique_ptr<sql::PreparedStatement> ps2(con->prepareStatement(
            "SELECT se.semester_name, c.course_code, c.course_title, c.credits, "
            "g.score, g.letter_grade, gs.grade_point "
            "FROM enrollments e "
            "JOIN grades g ON g.enrollment_id = e.enrollment_id "
            "JOIN grade_scale gs ON gs.letter_grade = g.letter_grade "
            "JOIN courses c ON c.course_id = e.course_id "
            "JOIN semesters se ON se.semester_id = e.semester_id "
            "WHERE e.student_id = ? "
            "ORDER BY se.start_date, c.course_code"));
        ps2->setInt(1, studentId);
        std::unique_ptr<sql::ResultSet> rs2(ps2->executeQuery());
        while (rs2->next()) {
            TranscriptLine line;
            line.semester = rs2->getString("semester_name");
            line.courseCode = rs2->getString("course_code");
            line.courseTitle = rs2->getString("course_title");
            line.credits = rs2->getDouble("credits");
            line.score = rs2->getDouble("score");
            line.letterGrade = rs2->getString("letter_grade");
            line.gradePoint = rs2->getDouble("grade_point");
            lines.push_back(line);
        }
        return true;
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
        return false;
    }
}

double Transcript::calculateCgpa() const {
    double totalPoints = 0;
    double totalCredits = 0;
    for (size_t i = 0; i < lines.size(); i++) {
        totalPoints = totalPoints + lines[i].gradePoint * lines[i].credits;
        totalCredits = totalCredits + lines[i].credits;
    }
    if (totalCredits == 0) {
        return 0;
    }
    return totalPoints / totalCredits;
}

void Transcript::print() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n=============== ACADEMIC TRANSCRIPT ===============" << std::endl;
    std::cout << "Student ID: " << studentId << std::endl;
    std::cout << "Name:       " << studentName << std::endl;
    std::cout << "Programme:  " << programmeName << std::endl;

    if (lines.empty()) {
        std::cout << "\nNo graded courses yet." << std::endl;
        return;
    }

    std::string currentSemester = "";
    double semesterPoints = 0;
    double semesterCredits = 0;

    for (size_t i = 0; i < lines.size(); i++) {
        // A new semester starts: close the last one and print a heading
        if (lines[i].semester != currentSemester) {
            if (currentSemester != "" && semesterCredits > 0) {
                std::cout << "Semester GPA: " << semesterPoints / semesterCredits << std::endl;
            }
            currentSemester = lines[i].semester;
            semesterPoints = 0;
            semesterCredits = 0;

            std::cout << "\n" << currentSemester << std::endl;
            std::cout << std::left << std::setw(10) << "Code" << std::setw(35) << "Course"
                      << std::setw(9) << "Credits" << std::setw(8) << "Score" << "Grade" << std::endl;
        }

        std::cout << std::left << std::setw(10) << lines[i].courseCode
                  << std::setw(35) << lines[i].courseTitle
                  << std::setw(9) << lines[i].credits
                  << std::setw(8) << lines[i].score
                  << lines[i].letterGrade << std::endl;

        semesterPoints = semesterPoints + lines[i].gradePoint * lines[i].credits;
        semesterCredits = semesterCredits + lines[i].credits;
    }

    if (semesterCredits > 0) {
        std::cout << "Semester GPA: " << semesterPoints / semesterCredits << std::endl;
    }
    std::cout << "\nCGPA: " << calculateCgpa() << std::endl;
    std::cout << "===================================================" << std::endl;
}
