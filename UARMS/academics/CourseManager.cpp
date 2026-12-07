#include "academics/CourseManager.h"
#include "common/DBConnection.h"
#include <iostream>
#include <memory>

// Turns the current database row into a Course object (NULL lecturer becomes 0)
static Course rowToCourse(sql::ResultSet* rs) {
    int lecturerId = rs->isNull("lecturer_id") ? 0 : rs->getInt("lecturer_id");
    return Course(rs->getInt("course_id"),
        rs->getString("course_code"),
        rs->getString("course_title"),
        rs->getDouble("credits"),
        rs->getInt("department_id"),
        lecturerId);
}

// Prints a clear message for the common MySQL errors
static void printError(sql::SQLException& e) {
    if (e.getErrorCode() == 1062) std::cout << "A course with that code already exists.\n";
    if (e.getErrorCode() == 1452) std::cout << "That department or lecturer doesn't exist.\n";
    if (e.getErrorCode() == 1451) std::cout << "Can't delete: students are registered for this course.\n";
    std::cout << "Database error: " << e.what() << "\n";
}

// Fills in the lecturer: a real ID, or NULL when it is 0
static void setLecturer(sql::PreparedStatement* ps, int position, int lecturerId) {
    if (lecturerId == 0) ps->setNull(position, sql::DataType::INTEGER);
    else ps->setInt(position, lecturerId);
}

bool CourseManager::create(const Course& course) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "INSERT INTO courses (course_code, course_title, credits, department_id, lecturer_id) "
            "VALUES (?, ?, ?, ?, ?)"));
        ps->setString(1, course.getCourseCode());
        ps->setString(2, course.getCourseTitle());
        ps->setDouble(3, course.getCredits());
        ps->setInt(4, course.getDepartmentId());
        setLecturer(ps.get(), 5, course.getLecturerId());
        ps->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

bool CourseManager::readById(int id, Course& result) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "SELECT * FROM courses WHERE course_id = ?"));
        ps->setInt(1, id);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        if (!rs->next()) return false;
        result = rowToCourse(rs.get());
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

std::vector<Course> CourseManager::readAll() {
    std::vector<Course> list;
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "SELECT * FROM courses ORDER BY course_code"));
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        while (rs->next()) list.push_back(rowToCourse(rs.get()));
    }
    catch (sql::SQLException& e) {
        printError(e);
    }
    return list;
}

bool CourseManager::update(const Course& course) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "UPDATE courses SET course_code = ?, course_title = ?, credits = ?, department_id = ?, "
            "lecturer_id = ? WHERE course_id = ?"));
        ps->setString(1, course.getCourseCode());
        ps->setString(2, course.getCourseTitle());
        ps->setDouble(3, course.getCredits());
        ps->setInt(4, course.getDepartmentId());
        setLecturer(ps.get(), 5, course.getLecturerId());
        ps->setInt(6, course.getCourseId());
        ps->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

bool CourseManager::remove(int id) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "DELETE FROM courses WHERE course_id = ?"));
        ps->setInt(1, id);
        return ps->executeUpdate() > 0;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

std::vector<Course> CourseManager::readByLecturer(int lecturerId) {
    std::vector<Course> list;
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "SELECT * FROM courses WHERE lecturer_id = ? ORDER BY course_code"));
        ps->setInt(1, lecturerId);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        while (rs->next()) list.push_back(rowToCourse(rs.get()));
    }
    catch (sql::SQLException& e) {
        printError(e);
    }
    return list;
}