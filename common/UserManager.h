#pragma once
#include "common/User.h"
#include <mysql/jdbc.h>
#include <string>
#include <vector>

class UserManager {
public:
    bool create(const User& user);

    bool readById(int id, User& result);

    bool readByPersonId(int personId, User& result);

    std::vector<User> readAll();

    bool update(const User& user);
    bool remove(int id);
    bool changePassword(int userId, const std::string& oldPassword, const std::string& newPassword);

private:
    static const std::string SELECT_SQL;
    static User readRow(sql::ResultSet* row);
};
