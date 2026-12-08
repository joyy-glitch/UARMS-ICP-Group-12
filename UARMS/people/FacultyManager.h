#pragma once
// Member 1. CRUD for faculty (persons + faculty tables, always saved together).

#include "people/Faculty.h"
#include <mysql/jdbc.h>
#include <string>
#include <vector>

class FacultyManager {
public:
    bool create(const Faculty& faculty);

    bool readById(int id, Faculty& result);

    std::vector<Faculty> readAll();

    bool update(const Faculty& faculty);

    bool remove(int id);
    int getLastCreatedId() const { return lastCreatedId; }

private:
    static const std::string SELECT_SQL;

    static Faculty readRow(sql::ResultSet* row);

    int lastCreatedId = 0;
};
