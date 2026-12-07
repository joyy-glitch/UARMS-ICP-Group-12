#include "common/PersonManager.h"
#include "common/DBConnection.h"
#include <iostream>
#include <memory>

const std::string PersonManager::SELECT_COLUMNS =
    "p.person_id, p.first_name, p.last_name, p.other_names, p.gender, p.date_of_birth, "
    "p.nationality, p.phone, p.email, p.address";

void PersonManager::setOptional(sql::PreparedStatement* stmt, int index, const std::string& value)
{
    if (value.empty()) {
        stmt->setNull(index, sql::DataType::VARCHAR);
    }
    else {
        stmt->setString(index, value);
    }
}

int PersonManager::insert(sql::Connection* con, const Person& person)
{
    std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
        "INSERT INTO persons (first_name, last_name, other_names, gender, date_of_birth, "
        "nationality, phone, email, address) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)"));
    stmt->setString(1, person.getFirstName());
    stmt->setString(2, person.getLastName());
    setOptional(stmt.get(), 3, person.getOtherNames());
    stmt->setString(4, person.getGender());
    stmt->setString(5, person.getDateOfBirth());
    stmt->setString(6, person.getNationality());
    stmt->setString(7, person.getPhone());
    stmt->setString(8, person.getEmail());
    setOptional(stmt.get(), 9, person.getAddress());
    stmt->executeUpdate();

    // LAST_INSERT_ID() belongs to this connection only, so it is safe with many users.
    std::unique_ptr<sql::Statement> idQuery(con->createStatement());
    std::unique_ptr<sql::ResultSet> rs(idQuery->executeQuery("SELECT LAST_INSERT_ID() AS id"));
    rs->next();
    return rs->getInt("id");
}

void PersonManager::update(sql::Connection* con, const Person& person)
{
    std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
        "UPDATE persons SET first_name = ?, last_name = ?, other_names = ?, gender = ?, "
        "date_of_birth = ?, nationality = ?, phone = ?, email = ?, address = ? "
        "WHERE person_id = ?"));
    stmt->setString(1, person.getFirstName());
    stmt->setString(2, person.getLastName());
    setOptional(stmt.get(), 3, person.getOtherNames());
    stmt->setString(4, person.getGender());
    stmt->setString(5, person.getDateOfBirth());
    stmt->setString(6, person.getNationality());
    stmt->setString(7, person.getPhone());
    stmt->setString(8, person.getEmail());
    setOptional(stmt.get(), 9, person.getAddress());
    stmt->setInt(10, person.getPersonId());
    stmt->executeUpdate();
}

void PersonManager::readRow(sql::ResultSet* row, Person& person)
{
    person.setPersonId(row->getInt("person_id"));
    person.setFirstName(row->getString("first_name"));
    person.setLastName(row->getString("last_name"));
    person.setOtherNames(row->getString("other_names"));      // NULL comes back as ""
    person.setGender(row->getString("gender"));
    person.setDateOfBirth(row->getString("date_of_birth"));
    person.setNationality(row->getString("nationality"));
    person.setPhone(row->getString("phone"));
    person.setEmail(row->getString("email"));
    person.setAddress(row->getString("address"));
}

std::string PersonManager::findRole(int personId)
{
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "SELECT CASE "
            "  WHEN EXISTS (SELECT 1 FROM students    WHERE person_id = ?) THEN 'Student' "
            "  WHEN EXISTS (SELECT 1 FROM faculty     WHERE person_id = ?) THEN 'Faculty' "
            "  WHEN EXISTS (SELECT 1 FROM admin_staff WHERE person_id = ?) THEN 'Admin' "
            "  ELSE '' END AS role"));
        stmt->setInt(1, personId);
        stmt->setInt(2, personId);
        stmt->setInt(3, personId);
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery());
        if (rs->next()) {
            return rs->getString("role");
        }
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "look up the person's role");
    }
    return "";
}
