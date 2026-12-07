#pragma once
#include "people/Student.h"
#include <mysql/jdbc.h>
#include <string>
#include <vector>

class StudentManager {
public:
    bool create(const Student& student);

    bool readById(int id, Student& result);

    std::vector<Student> readAll();

    std::vector<Student> searchByName(const std::string& text);

    bool update(const Student& student);

    bool remove(int id);

    int getLastCreatedId() const { return lastCreatedId; }

private:
    static const std::string SELECT_SQL;

    static Student readRow(sql::ResultSet* row);

    int lastCreatedId = 0;
};
