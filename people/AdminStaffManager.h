#pragma once
#include "people/AdminStaff.h"
#include <mysql/jdbc.h>
#include <string>
#include <vector>

class AdminStaffManager {
public:
    bool create(const AdminStaff& staff);

    bool readById(int id, AdminStaff& result);

    std::vector<AdminStaff> readAll();

    bool update(const AdminStaff& staff);

    bool remove(int id);

    int getLastCreatedId() const { return lastCreatedId; }

private:
    static const std::string SELECT_SQL;

    static AdminStaff readRow(sql::ResultSet* row);

    int lastCreatedId = 0;
};
