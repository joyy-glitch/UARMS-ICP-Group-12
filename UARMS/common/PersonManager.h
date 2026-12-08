#pragma once
#include "common/Person.h"
#include <mysql/jdbc.h>
#include <string>

class PersonManager {
public:
    static const std::string SELECT_COLUMNS;

    static int insert(sql::Connection* con, const Person& person);
    static void update(sql::Connection* con, const Person& person);

    static void readRow(sql::ResultSet* row, Person& person);

    static std::string findRole(int personId);

    static void setOptional(sql::PreparedStatement* stmt, int index, const std::string& value);
};
