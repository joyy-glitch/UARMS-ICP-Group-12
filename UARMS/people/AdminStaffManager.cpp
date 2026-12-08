#include "people/AdminStaffManager.h"
#include "common/DBConnection.h"
#include "common/PersonManager.h"
#include <iostream>
#include <memory>

const std::string AdminStaffManager::SELECT_SQL =
    "SELECT " + PersonManager::SELECT_COLUMNS + ", a.job_title, a.office, a.hire_date "
    "FROM persons p "
    "JOIN admin_staff a ON a.person_id = p.person_id ";

AdminStaff AdminStaffManager::readRow(sql::ResultSet* row)
{
    AdminStaff staff;
    PersonManager::readRow(row, staff);
    staff.setJobTitle(row->getString("job_title"));
    staff.setOffice(row->getString("office"));
    staff.setHireDate(row->getString("hire_date"));
    return staff;
}

bool AdminStaffManager::create(const AdminStaff& staff)
{
    try {
        sql::Connection* con = DBConnection::get();
        con->setAutoCommit(false);    // both rows are saved, or neither

        int newId = PersonManager::insert(con, staff);

        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "INSERT INTO admin_staff (person_id, job_title, office, hire_date) VALUES (?, ?, ?, ?)"));
        stmt->setInt(1, newId);
        stmt->setString(2, staff.getJobTitle());
        PersonManager::setOptional(stmt.get(), 3, staff.getOffice());
        stmt->setString(4, staff.getHireDate());
        stmt->executeUpdate();

        con->commit();
        con->setAutoCommit(true);
        lastCreatedId = newId;
        return true;
    }
    catch (sql::SQLException& e) {
        DBConnection::rollback();
        DBConnection::printError(e, "save the admin staff member");
        return false;
    }
}

bool AdminStaffManager::readById(int id, AdminStaff& result)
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
        DBConnection::printError(e, "read the admin staff member");
    }
    return false;
}

std::vector<AdminStaff> AdminStaffManager::readAll()
{
    std::vector<AdminStaff> list;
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
        DBConnection::printError(e, "read the admin staff list");
    }
    return list;
}

bool AdminStaffManager::update(const AdminStaff& staff)
{
    AdminStaff existing;
    if (!readById(staff.getPersonId(), existing)) {
        return false;
    }

    try {
        sql::Connection* con = DBConnection::get();
        con->setAutoCommit(false);

        PersonManager::update(con, staff);

        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "UPDATE admin_staff SET job_title = ?, office = ?, hire_date = ? WHERE person_id = ?"));
        stmt->setString(1, staff.getJobTitle());
        PersonManager::setOptional(stmt.get(), 2, staff.getOffice());
        stmt->setString(3, staff.getHireDate());
        stmt->setInt(4, staff.getPersonId());
        stmt->executeUpdate();

        con->commit();
        con->setAutoCommit(true);
        return true;
    }
    catch (sql::SQLException& e) {
        DBConnection::rollback();
        DBConnection::printError(e, "update the admin staff member");
        return false;
    }
}

bool AdminStaffManager::remove(int id)
{
    try {
        sql::Connection* con = DBConnection::get();
        // Deleting the persons row also deletes the admin_staff and users rows (ON DELETE CASCADE).
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "DELETE FROM persons WHERE person_id = ? "
            "AND EXISTS (SELECT 1 FROM admin_staff WHERE person_id = ?)"));
        stmt->setInt(1, id);
        stmt->setInt(2, id);
        return stmt->executeUpdate() > 0;
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "delete the admin staff member");
        return false;
    }
}
