#include "common/Login.h"
#include "common/DBConnection.h"
#include "common/Input.h"
#include <iostream>
#include <memory>

namespace {
    const int MAX_TRIES = 3;
}

bool login(User& user)
{
    try {
        sql::Connection* con = DBConnection::get();
        // The typed password is hashed by MySQL and compared with the stored hash.
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(
            "SELECT u.user_id, u.person_id, u.role, u.is_active, "
            "CONCAT(p.first_name, ' ', p.last_name) AS full_name "
            "FROM users u JOIN persons p ON p.person_id = u.person_id "
            "WHERE u.username = ? AND u.password_hash = SHA2(?, 256)"));
        stmt->setString(1, user.getUsername());
        stmt->setString(2, user.getPassword());
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery());

        user.clearPassword();    

        if (!rs->next()) {
            std::cout << "  Wrong username or password.\n";   //  so as to not expose which one was wrong
            return false;
        }
        if (!rs->getBoolean("is_active")) {
            std::cout << "  This account has been disabled. Please see the Registry.\n";
            return false;
        }

        user.setUserId(rs->getInt("user_id"));
        user.setPersonId(rs->getInt("person_id"));
        user.setRole(rs->getString("role"));
        user.setIsActive(true);
        user.setFullName(rs->getString("full_name"));
        return true;
    }
    catch (sql::SQLException& e) {
        user.clearPassword();
        DBConnection::printError(e, "log in");
        return false;
    }
}

bool loginScreen(User& user)
{
    std::cout << "\n==============================================\n"
              << "   UARMS - Ashesi Academic Record System\n"
              << "==============================================\n";

    for (int attempt = 1; attempt <= MAX_TRIES; attempt++) {
        std::cout << "\nLogin (attempt " << attempt << " of " << MAX_TRIES << ")\n";
        user = User();
        user.setUsername(Input::readText("  Username"));
        user.setPassword(Input::readPassword("  Password"));

        if (login(user)) {
            std::cout << "\nWelcome, " << user.getFullName() << " (" << user.getRole() << ").\n";
            return true;
        }
    }

    std::cout << "\nToo many failed attempts. The program will close.\n";
    return false;
}
