#include "common/UserManager.h"
#include "common/DBConnection.h"
#include <iostream>
#include <memory>

const std::string UserManager::SELECT_SQL =
    "SELECT u.user_id, u.person_id, u.username, u.role, u.is_active, "
    "CONCAT(p.first_name, ' ', p.last_name) AS full_name "
    "FROM users u JOIN persons p ON p.person_id = u.person_id ";

User UserManager::readRow(sql::ResultSet* row)
{
    User user;
    user.setUserId(row->getInt("user_id"));
    user.setPersonId(row->getInt("person_id"));
    user.setUsername(row->getString("username"));
    user.setRole(row->getString("role"));
    user.setIsActive(row->getBoolean("is_active"));
    user.setFullName(row->getString("full_name"));
    return user;
}

bool UserManager::create(const User& user)
{
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "INSERT INTO users (person_id, username, password_hash, role, is_active) "
            "VALUES (?, ?, SHA2(?, 256), ?, ?)"));
        stmt->setInt(1, user.getPersonId());
        stmt->setString(2, user.getUsername());
        stmt->setString(3, user.getPassword());
        stmt->setString(4, user.getRole());
        stmt->setBoolean(5, user.getIsActive());
        stmt->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "create the login account");
        return false;
    }
}

bool UserManager::readById(int id, User& result)
{
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            SELECT_SQL + "WHERE u.user_id = ?"));
        stmt->setInt(1, id);
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery());
        if (rs->next()) {
            result = readRow(rs.get());
            return true;
        }
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "read the login account");
    }
    return false;
}

bool UserManager::readByPersonId(int personId, User& result)
{
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            SELECT_SQL + "WHERE u.person_id = ?"));
        stmt->setInt(1, personId);
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery());
        if (rs->next()) {
            result = readRow(rs.get());
            return true;
        }
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "read the login account");
    }
    return false;
}

std::vector<User> UserManager::readAll()
{
    std::vector<User> users;
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            SELECT_SQL + "ORDER BY u.username"));
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery());
        while (rs->next()) {
            users.push_back(readRow(rs.get()));
        }
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "read the login accounts");
    }
    return users;
}

bool UserManager::update(const User& user)
{
    User existing;
    if (!readById(user.getUserId(), existing)) {
        return false;
    }

    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt;

        if (user.getPassword().empty()) {
            stmt.reset(con->prepareStatement(
                "UPDATE users SET username = ?, role = ?, is_active = ? WHERE user_id = ?"));
            stmt->setString(1, user.getUsername());
            stmt->setString(2, user.getRole());
            stmt->setBoolean(3, user.getIsActive());
            stmt->setInt(4, user.getUserId());
        }
        else {
            stmt.reset(con->prepareStatement(
                "UPDATE users SET username = ?, role = ?, is_active = ?, password_hash = SHA2(?, 256) "
                "WHERE user_id = ?"));
            stmt->setString(1, user.getUsername());
            stmt->setString(2, user.getRole());
            stmt->setBoolean(3, user.getIsActive());
            stmt->setString(4, user.getPassword());
            stmt->setInt(5, user.getUserId());
        }
        stmt->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "update the login account");
        return false;
    }
}

bool UserManager::remove(int id)
{
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "DELETE FROM users WHERE user_id = ?"));
        stmt->setInt(1, id);
        return stmt->executeUpdate() > 0;
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "delete the login account");
        return false;
    }
}

bool UserManager::changePassword(int userId, const std::string& oldPassword, const std::string& newPassword)
{
    try {
        sql::Connection* con = DBConnection::get();
        // Only changes the row if the old password is right.
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "UPDATE users SET password_hash = SHA2(?, 256) "
            "WHERE user_id = ? AND password_hash = SHA2(?, 256)"));
        stmt->setString(1, newPassword);
        stmt->setInt(2, userId);
        stmt->setString(3, oldPassword);
        return stmt->executeUpdate() > 0;
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "change the password");
        return false;
    }
}
