#include "academics/EnrollmentManager.h"
#include "common/DBConnection.h"
#include <iostream>
#include <memory>

// Turns the current database row into an Enrollment object
static Enrollment rowToEnrollment(sql::ResultSet* rs) {
    return Enrollment(rs->getInt("enrollment_id"),
        rs->getInt("student_id"),
        rs->getInt("course_id"),
        rs->getInt("semester_id"),
        rs->getString("enrolled_on"));
}

// Prints a clear message for the common MySQL errors
static void printError(sql::SQLException& e) {
    if (e.getErrorCode() == 1062) std::cout << "This student is already registered for that course this semester.\n";
    if (e.getErrorCode() == 1452) std::cout << "That student, course or semester doesn't exist.\n";
    if (e.getErrorCode() == 1451) std::cout << "Can't drop: this course has already been graded.\n";
    std::cout << "Database error: " << e.what() << "\n";
}

// Runs a SELECT that has one ? and returns all matching enrollments
static std::vector<Enrollment> readList(const std::string& query, int value1, int value2 = 0) {
    std::vector<Enrollment> list;
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(query));
        if (value1 != 0) ps->setInt(1, value1);
        if (value2 != 0) ps->setInt(2, value2);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        while (rs->next()) list.push_back(rowToEnrollment(rs.get()));
    }
    catch (sql::SQLException& e) {
        printError(e);
    }
    return list;
}

// Returns true only if the student exists and their status is Active
static bool studentIsActive(int studentId) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "SELECT status FROM students WHERE person_id = ?"));
        ps->setInt(1, studentId);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        if (!rs->next()) {
            std::cout << "No student with that ID.\n";
            return false;
        }
        if (rs->getString("status") != "Active") {
            std::cout << "Only Active students can register (this student is "
                << rs->getString("status") << ").\n";
            return false;
        }
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

bool EnrollmentManager::create(const Enrollment& enrollment) {
    if (!studentIsActive(enrollment.getStudentId())) return false;
    if (isRegistered(enrollment.getStudentId(), enrollment.getCourseId(), enrollment.getSemesterId())) {
        std::cout << "This student is already registered for that course this semester.\n";
        return false;
    }
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "INSERT INTO enrollments (student_id, course_id, semester_id) VALUES (?, ?, ?)"));
        ps->setInt(1, enrollment.getStudentId());
        ps->setInt(2, enrollment.getCourseId());
        ps->setInt(3, enrollment.getSemesterId());
        ps->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

bool EnrollmentManager::readById(int id, Enrollment& result) {
    std::vector<Enrollment> list = readList("SELECT * FROM enrollments WHERE enrollment_id = ?", id);
    if (list.empty()) return false;
    result = list[0];
    return true;
}

std::vector<Enrollment> EnrollmentManager::readAll() {
    return readList("SELECT * FROM enrollments ORDER BY semester_id DESC, student_id", 0);
}

bool EnrollmentManager::update(const Enrollment& enrollment) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "UPDATE enrollments SET student_id = ?, course_id = ?, semester_id = ? WHERE enrollment_id = ?"));
        ps->setInt(1, enrollment.getStudentId());
        ps->setInt(2, enrollment.getCourseId());
        ps->setInt(3, enrollment.getSemesterId());
        ps->setInt(4, enrollment.getEnrollmentId());
        ps->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

bool EnrollmentManager::remove(int id) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "DELETE FROM enrollments WHERE enrollment_id = ?"));
        ps->setInt(1, id);
        return ps->executeUpdate() > 0;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

std::vector<Enrollment> EnrollmentManager::readByStudent(int studentId) {
    return readList("SELECT * FROM enrollments WHERE student_id = ? ORDER BY semester_id DESC", studentId);
}

std::vector<Enrollment> EnrollmentManager::readByCourse(int courseId, int semesterId) {
    return readList("SELECT * FROM enrollments WHERE course_id = ? AND semester_id = ? ORDER BY student_id",
        courseId, semesterId);
}

bool EnrollmentManager::isRegistered(int studentId, int courseId, int semesterId) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "SELECT COUNT(*) FROM enrollments WHERE student_id = ? AND course_id = ? AND semester_id = ?"));
        ps->setInt(1, studentId);
        ps->setInt(2, courseId);
        ps->setInt(3, semesterId);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        rs->next();
        return rs->getInt(1) > 0;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}