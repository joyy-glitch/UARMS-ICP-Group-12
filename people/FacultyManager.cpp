#include "people/FacultyManager.h"
#include "common/DBConnection.h"
#include "common/PersonManager.h"
#include <iostream>
#include <memory>

const std::string FacultyManager::SELECT_SQL =
    "SELECT " + PersonManager::SELECT_COLUMNS + ", "
    "f.department_id, f.academic_rank, f.highest_qualification, f.specialization, f.hire_date, "
    "d.department_name "
    "FROM persons p "
    "JOIN faculty f ON f.person_id = p.person_id "
    "LEFT JOIN departments d ON d.department_id = f.department_id ";

Faculty FacultyManager::readRow(sql::ResultSet* row)
{
    Faculty faculty;
    PersonManager::readRow(row, faculty);
    faculty.setDepartmentId(row->getInt("department_id"));
    faculty.setAcademicRank(row->getString("academic_rank"));
    faculty.setHighestQualification(row->getString("highest_qualification"));
    faculty.setSpecialization(row->getString("specialization"));
    faculty.setHireDate(row->getString("hire_date"));
    faculty.setDepartmentName(row->getString("department_name"));
    return faculty;
}

bool FacultyManager::create(const Faculty& faculty)
{
    try {
        sql::Connection* con = DBConnection::get();
        con->setAutoCommit(false);    // both rows are saved, or neither

        int newId = PersonManager::insert(con, faculty);

        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "INSERT INTO faculty (person_id, department_id, academic_rank, highest_qualification, "
            "specialization, hire_date) VALUES (?, ?, ?, ?, ?, ?)"));
        stmt->setInt(1, newId);
        stmt->setInt(2, faculty.getDepartmentId());
        stmt->setString(3, faculty.getAcademicRank());
        stmt->setString(4, faculty.getHighestQualification());
        PersonManager::setOptional(stmt.get(), 5, faculty.getSpecialization());
        stmt->setString(6, faculty.getHireDate());
        stmt->executeUpdate();

        con->commit();
        con->setAutoCommit(true);
        lastCreatedId = newId;
        return true;
    }
    catch (sql::SQLException& e) {
        DBConnection::rollback();
        DBConnection::printError(e, "save the faculty member");
        return false;
    }
}

bool FacultyManager::readById(int id, Faculty& result)
{
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            SELECT_SQL + "WHERE p.person_id = ?"));
        stmt->setInt(1, id);
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery());
        if (rs->next()) {
            result = readRow(rs.get());
            return true;
        }
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "read the faculty member");
    }
    return false;
}

std::vector<Faculty> FacultyManager::readAll()
{
    std::vector<Faculty> list;
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            SELECT_SQL + "ORDER BY p.last_name, p.first_name"));
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery());
        while (rs->next()) {
            list.push_back(readRow(rs.get()));
        }
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "read the faculty list");
    }
    return list;
}

bool FacultyManager::update(const Faculty& faculty)
{
    Faculty existing;
    if (!readById(faculty.getPersonId(), existing)) {
        return false;
    }

    try {
        sql::Connection* con = DBConnection::get();
        con->setAutoCommit(false);

        PersonManager::update(con, faculty);

        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "UPDATE faculty SET department_id = ?, academic_rank = ?, highest_qualification = ?, "
            "specialization = ?, hire_date = ? WHERE person_id = ?"));
        stmt->setInt(1, faculty.getDepartmentId());
        stmt->setString(2, faculty.getAcademicRank());
        stmt->setString(3, faculty.getHighestQualification());
        PersonManager::setOptional(stmt.get(), 4, faculty.getSpecialization());
        stmt->setString(5, faculty.getHireDate());
        stmt->setInt(6, faculty.getPersonId());
        stmt->executeUpdate();

        con->commit();
        con->setAutoCommit(true);
        return true;
    }
    catch (sql::SQLException& e) {
        DBConnection::rollback();
        DBConnection::printError(e, "update the faculty member");
        return false;
    }
}

bool FacultyManager::remove(int id)
{
    try {
        sql::Connection* con = DBConnection::get();
        // Deleting the persons row also deletes the faculty and users rows (ON DELETE CASCADE).
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "DELETE FROM persons WHERE person_id = ? "
            "AND EXISTS (SELECT 1 FROM faculty WHERE person_id = ?)"));
        stmt->setInt(1, id);
        stmt->setInt(2, id);
        return stmt->executeUpdate() > 0;
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "delete the faculty member");
        return false;
    }
}
