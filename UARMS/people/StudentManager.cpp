#include "people/StudentManager.h"
#include "common/DBConnection.h"
#include "common/PersonManager.h"
#include <iostream>
#include <memory>

const std::string StudentManager::SELECT_SQL =
    "SELECT " + PersonManager::SELECT_COLUMNS + ", "
    "s.programme_id, s.admission_year, s.previous_school, s.guardian_name, s.guardian_phone, "
    "s.status, pr.programme_name "
    "FROM persons p "
    "JOIN students s ON s.person_id = p.person_id "
    "LEFT JOIN programmes pr ON pr.programme_id = s.programme_id ";

Student StudentManager::readRow(sql::ResultSet* row)
{
    Student student;
    PersonManager::readRow(row, student);
    student.setProgrammeId(row->getInt("programme_id"));
    student.setAdmissionYear(row->getInt("admission_year"));
    student.setPreviousSchool(row->getString("previous_school"));
    student.setGuardianName(row->getString("guardian_name"));
    student.setGuardianPhone(row->getString("guardian_phone"));
    student.setStatus(row->getString("status"));
    student.setProgrammeName(row->getString("programme_name"));
    return student;
}

bool StudentManager::create(const Student& student)
{
    try {
        sql::Connection* con = DBConnection::get();
        con->setAutoCommit(false);    // both rows are saved, or neither

        int newId = PersonManager::insert(con, student);

        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "INSERT INTO students (person_id, programme_id, admission_year, previous_school, "
            "guardian_name, guardian_phone, status) VALUES (?, ?, ?, ?, ?, ?, ?)"));
        stmt->setInt(1, newId);
        stmt->setInt(2, student.getProgrammeId());
        stmt->setInt(3, student.getAdmissionYear());
        PersonManager::setOptional(stmt.get(), 4, student.getPreviousSchool());
        PersonManager::setOptional(stmt.get(), 5, student.getGuardianName());
        PersonManager::setOptional(stmt.get(), 6, student.getGuardianPhone());
        stmt->setString(7, student.getStatus());
        stmt->executeUpdate();

        con->commit();
        con->setAutoCommit(true);
        lastCreatedId = newId;
        return true;
    }
    catch (sql::SQLException& e) {
        DBConnection::rollback();
        DBConnection::printError(e, "save the student");
        return false;
    }
}

bool StudentManager::readById(int id, Student& result)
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
        DBConnection::printError(e, "read the student");
    }
    return false;
}

std::vector<Student> StudentManager::readAll()
{
    std::vector<Student> students;
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            SELECT_SQL + "ORDER BY p.last_name, p.first_name"));
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery());
        while (rs->next()) {
            students.push_back(readRow(rs.get()));
        }
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "read the students");
    }
    return students;
}

std::vector<Student> StudentManager::searchByName(const std::string& text)
{
    std::vector<Student> students;
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            SELECT_SQL + "WHERE CONCAT_WS(' ', p.first_name, p.other_names, p.last_name) LIKE ? "
                         "ORDER BY p.last_name, p.first_name"));
        stmt->setString(1, "%" + text + "%");
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery());
        while (rs->next()) {
            students.push_back(readRow(rs.get()));
        }
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "search the students");
    }
    return students;
}

bool StudentManager::update(const Student& student)
{
    Student existing;
    if (!readById(student.getPersonId(), existing)) {
        return false;
    }

    try {
        sql::Connection* con = DBConnection::get();
        con->setAutoCommit(false);

        PersonManager::update(con, student);

        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "UPDATE students SET programme_id = ?, admission_year = ?, previous_school = ?, "
            "guardian_name = ?, guardian_phone = ?, status = ? WHERE person_id = ?"));
        stmt->setInt(1, student.getProgrammeId());
        stmt->setInt(2, student.getAdmissionYear());
        PersonManager::setOptional(stmt.get(), 3, student.getPreviousSchool());
        PersonManager::setOptional(stmt.get(), 4, student.getGuardianName());
        PersonManager::setOptional(stmt.get(), 5, student.getGuardianPhone());
        stmt->setString(6, student.getStatus());
        stmt->setInt(7, student.getPersonId());
        stmt->executeUpdate();

        con->commit();
        con->setAutoCommit(true);
        return true;
    }
    catch (sql::SQLException& e) {
        DBConnection::rollback();
        DBConnection::printError(e, "update the student");
        return false;
    }
}

bool StudentManager::remove(int id)
{
    try {
        sql::Connection* con = DBConnection::get();
        // Deleting the persons row also deletes the students and users rows (ON DELETE CASCADE).
        // MySQL refuses it if the student has enrollments or fees (ON DELETE RESTRICT).
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "DELETE FROM persons WHERE person_id = ? "
            "AND EXISTS (SELECT 1 FROM students WHERE person_id = ?)"));
        stmt->setInt(1, id);
        stmt->setInt(2, id);
        return stmt->executeUpdate() > 0;
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "delete the student");
        return false;
    }
}
