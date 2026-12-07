#include "academics/SemesterManager.h"
#include "common/DBConnection.h"
#include <iostream>
#include <memory>

// Turns the current database row into a Semester object
static Semester rowToSemester(sql::ResultSet* rs) {
    return Semester(rs->getInt("semester_id"),
        rs->getString("semester_name"),
        rs->getString("academic_year"),
        rs->getString("start_date"),
        rs->getString("end_date"));
}

// Prints a clear message for the common MySQL errors
static void printError(sql::SQLException& e) {
    if (e.getErrorCode() == 1062) std::cout << "A semester with that name already exists.\n";
    if (e.getErrorCode() == 1292) std::cout << "Dates must be real dates written as YYYY-MM-DD.\n";
    if (e.getErrorCode() == 1451) std::cout << "Can't delete: registrations or fees use this semester.\n";
    std::cout << "Database error: " << e.what() << "\n";
}

// Checks the end date comes after the start date
static bool datesAreValid(const Semester& semester) {
    if (semester.getEndDate() <= semester.getStartDate()) {
        std::cout << "The end date must be after the start date.\n";
        return false;
    }
    return true;
}

bool SemesterManager::create(const Semester& semester) {
    if (!datesAreValid(semester)) return false;
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "INSERT INTO semesters (semester_name, academic_year, start_date, end_date) VALUES (?, ?, ?, ?)"));
        ps->setString(1, semester.getSemesterName());
        ps->setString(2, semester.getAcademicYear());
        ps->setString(3, semester.getStartDate());
        ps->setString(4, semester.getEndDate());
        ps->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

bool SemesterManager::readById(int id, Semester& result) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "SELECT * FROM semesters WHERE semester_id = ?"));
        ps->setInt(1, id);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        if (!rs->next()) return false;
        result = rowToSemester(rs.get());
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

std::vector<Semester> SemesterManager::readAll() {
    std::vector<Semester> list;
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "SELECT * FROM semesters ORDER BY start_date DESC"));
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        while (rs->next()) list.push_back(rowToSemester(rs.get()));
    }
    catch (sql::SQLException& e) {
        printError(e);
    }
    return list;
}

bool SemesterManager::update(const Semester& semester) {
    if (!datesAreValid(semester)) return false;
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "UPDATE semesters SET semester_name = ?, academic_year = ?, start_date = ?, end_date = ? "
            "WHERE semester_id = ?"));
        ps->setString(1, semester.getSemesterName());
        ps->setString(2, semester.getAcademicYear());
        ps->setString(3, semester.getStartDate());
        ps->setString(4, semester.getEndDate());
        ps->setInt(5, semester.getSemesterId());
        ps->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

bool SemesterManager::remove(int id) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "DELETE FROM semesters WHERE semester_id = ?"));
        ps->setInt(1, id);
        return ps->executeUpdate() > 0;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}