#pragma once
#include <vector>
#include "academics/Department.h"

// Adds, reads, updates and deletes departments in the database
class DepartmentManager {
public:
    // Adds a new department (MySQL creates the ID)
    bool create(const Department& department);
    // Finds one department by ID; returns false if not found
    bool readById(int id, Department& result);
    // Returns every department, sorted by name
    std::vector<Department> readAll();
    // Saves changes to an existing department
    bool update(const Department& department);
    // Deletes a department; returns false if not found or still in use
    bool remove(int id);
};