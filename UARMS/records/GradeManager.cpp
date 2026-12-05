#include "records/GradeManager.h"
#include "common/DBConnection.h"
#include <mysql/jdbc.h>
#include <iostream>
#include <iomanip>
#include <memory>

// Turns the current row of a query into a Grade object.
static Grade gradeFromRow(sql::ResultSet* rs) {
    int gradedBy = 0;
    if (!rs->isNull("graded_by")) {
        gradedBy = rs->getInt("graded_by");
    }
    std::string letter = rs->getString("letter_grade");
    std::string gradedOn = rs->getString("graded_on");
    return Grade(rs->getInt("grade_id"), rs->getInt("enrollment_id"),
                 rs->getDouble("score"), letter, gradedBy, gradedOn);
}

bool GradeManager::create(const Grade& grade) {
    std::string letter = letterForScore(grade.getScore());
    if (letter == "") {
        std::cout << "No letter grade matches this score. Check the grade_scale table." << std::endl;
        return false;
    }

    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "INSERT INTO grades (enrollment_id, score, letter_grade, graded_by) VALUES (?, ?, ?, ?)"));
        ps->setInt(1, grade.getEnrollmentId());
        ps->setDouble(2, grade.getScore());
        ps->setString(3, letter);
        if (grade.getGradedBy() == 0) {
            ps->setNull(4, sql::DataType::INTEGER);
        } else {
            ps->setInt(4, grade.getGradedBy());
        }
        ps->executeUpdate();
        return true;
    } catch (sql::SQLException& e) {
        if (e.getErrorCode() == 1062) {
            std::cout << "This student already has a grade for this course. Use 'change grade' instead." << std::endl;
        } else {
            std::cout << "Database error: " << e.what() << std::endl;
        }
        return false;
    }
}

bool GradeManager::readById(int id, Grade& result) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "SELECT grade_id, enrollment_id, score, letter_grade, graded_by, graded_on "
            "FROM grades WHERE grade_id = ?"));
        ps->setInt(1, id);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        if (rs->next()) {
            result = gradeFromRow(rs.get());
            return true;
        }
        return false;
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
        return false;
    }
}

std::vector<Grade> GradeManager::readAll() {
    std::vector<Grade> grades;
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "SELECT grade_id, enrollment_id, score, letter_grade, graded_by, graded_on "
            "FROM grades ORDER BY grade_id"));
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        while (rs->next()) {
            grades.push_back(gradeFromRow(rs.get()));
        }
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
    }
    return grades;
}

bool GradeManager::update(const Grade& grade) {
    std::string letter = letterForScore(grade.getScore());
    if (letter == "") {
        std::cout << "No letter grade matches this score. Check the grade_scale table." << std::endl;
        return false;
    }

    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "UPDATE grades SET score = ?, letter_grade = ?, graded_by = ?, graded_on = NOW() "
            "WHERE grade_id = ?"));
        ps->setDouble(1, grade.getScore());
        ps->setString(2, letter);
        if (grade.getGradedBy() == 0) {
            ps->setNull(3, sql::DataType::INTEGER);
        } else {
            ps->setInt(3, grade.getGradedBy());
        }
        ps->setInt(4, grade.getGradeId());
        return ps->executeUpdate() > 0;
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
        return false;
    }
}

bool GradeManager::remove(int id) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "DELETE FROM grades WHERE grade_id = ?"));
        ps->setInt(1, id);
        return ps->executeUpdate() > 0;
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
        return false;
    }
}

std::string GradeManager::letterForScore(double score) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "SELECT letter_grade FROM grade_scale WHERE ? BETWEEN min_score AND max_score"));
        ps->setDouble(1, score);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        if (rs->next()) {
            std::string letter = rs->getString("letter_grade");
            return letter;
        }
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
    }
    return "";
}

bool GradeManager::isLecturerOf(int lecturerId, int enrollmentId) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "SELECT COUNT(*) AS total FROM enrollments e "
            "JOIN courses c ON c.course_id = e.course_id "
            "WHERE e.enrollment_id = ? AND c.lecturer_id = ?"));
        ps->setInt(1, enrollmentId);
        ps->setInt(2, lecturerId);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        if (rs->next()) {
            return rs->getInt("total") > 0;
        }
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
    }
    return false;
}

void GradeManager::showCourseStudents(int lecturerId) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "SELECT e.enrollment_id, c.course_code, s.semester_name, p.person_id, "
            "p.first_name, p.last_name, g.grade_id, g.score, g.letter_grade "
            "FROM enrollments e "
            "JOIN courses c ON c.course_id = e.course_id "
            "JOIN semesters s ON s.semester_id = e.semester_id "
            "JOIN persons p ON p.person_id = e.student_id "
            "LEFT JOIN grades g ON g.enrollment_id = e.enrollment_id "
            "WHERE c.lecturer_id = ? "
            "ORDER BY s.start_date, c.course_code, p.last_name"));
        ps->setInt(1, lecturerId);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());

        std::cout << std::left
                  << std::setw(12) << "Enroll ID" << std::setw(10) << "Course"
                  << std::setw(18) << "Semester" << std::setw(10) << "Stud ID"
                  << std::setw(25) << "Name" << std::setw(10) << "Grade ID"
                  << std::setw(8) << "Score" << "Grade" << std::endl;

        int count = 0;
        while (rs->next()) {
            std::string course = rs->getString("course_code");
            std::string semester = rs->getString("semester_name");
            std::string firstName = rs->getString("first_name");
            std::string lastName = rs->getString("last_name");

            std::cout << std::left
                      << std::setw(12) << rs->getInt("enrollment_id")
                      << std::setw(10) << course
                      << std::setw(18) << semester
                      << std::setw(10) << rs->getInt("person_id")
                      << std::setw(25) << (firstName + " " + lastName);

            if (rs->isNull("grade_id")) {
                std::cout << "Not graded yet" << std::endl;
            } else {
                std::string letter = rs->getString("letter_grade");
                std::cout << std::setw(10) << rs->getInt("grade_id")
                          << std::setw(8) << (double)rs->getDouble("score")
                          << letter << std::endl;
            }
            count++;
        }
        if (count == 0) {
            std::cout << "You have no students in your courses yet." << std::endl;
        }
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
    }
}
