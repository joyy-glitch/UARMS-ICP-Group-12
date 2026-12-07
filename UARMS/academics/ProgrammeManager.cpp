#include "academics/ProgrammeManager.h"
#include "common/DBConnection.h"
#include <iostream>
#include <memory>

// Turns the current database row into a Programme object
static Programme rowToProgramme(sql::ResultSet* rs) {
    return Programme(rs->getInt("programme_id"),
        rs->getInt("department_id"),
        rs->getString("programme_name"),
        rs->getString("degree_type"),
        rs->getInt("duration_years"),
        rs->getDouble("required_credits"));
}

// Prints a clear message for the common MySQL errors
static void printError(sql::SQLException& e) {
    if (e.getErrorCode() == 1062) std::cout << "A programme with that name already exists.\n";
    if (e.getErrorCode() == 1452) std::cout << "That department doesn't exist.\n";
    if (e.getErrorCode() == 1451) std::cout << "Can't delete: students are still in this programme.\n";
    std::cout << "Database error: " << e.what() << "\n";
}

bool ProgrammeManager::create(const Programme& programme) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "INSERT INTO programmes (department_id, programme_name, degree_type, duration_years, required_credits) "
            "VALUES (?, ?, ?, ?, ?)"));
        ps->setInt(1, programme.getDepartmentId());
        ps->setString(2, programme.getProgrammeName());
        ps->setString(3, programme.getDegreeType());
        ps->setInt(4, programme.getDurationYears());
        ps->setDouble(5, programme.getRequiredCredits());
        ps->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

bool ProgrammeManager::readById(int id, Programme& result) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "SELECT * FROM programmes WHERE programme_id = ?"));
        ps->setInt(1, id);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        if (!rs->next()) return false;
        result = rowToProgramme(rs.get());
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

std::vector<Programme> ProgrammeManager::readAll() {
    std::vector<Programme> list;
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "SELECT * FROM programmes ORDER BY programme_name"));
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        while (rs->next()) list.push_back(rowToProgramme(rs.get()));
    }
    catch (sql::SQLException& e) {
        printError(e);
    }
    return list;
}

bool ProgrammeManager::update(const Programme& programme) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "UPDATE programmes SET department_id = ?, programme_name = ?, degree_type = ?, "
            "duration_years = ?, required_credits = ? WHERE programme_id = ?"));
        ps->setInt(1, programme.getDepartmentId());
        ps->setString(2, programme.getProgrammeName());
        ps->setString(3, programme.getDegreeType());
        ps->setInt(4, programme.getDurationYears());
        ps->setDouble(5, programme.getRequiredCredits());
        ps->setInt(6, programme.getProgrammeId());
        ps->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}

bool ProgrammeManager::remove(int id) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "DELETE FROM programmes WHERE programme_id = ?"));
        ps->setInt(1, id);
        return ps->executeUpdate() > 0;
    }
    catch (sql::SQLException& e) {
        printError(e);
        return false;
    }
}