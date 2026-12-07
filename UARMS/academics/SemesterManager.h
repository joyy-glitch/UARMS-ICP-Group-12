#pragma once
#include <vector>
#include "academics/Semester.h"

// Adds, reads, updates and deletes semesters in the database
class SemesterManager {
public:
    // Adds a new semester (MySQL creates the ID)
    bool create(const Semester& semester);
    // Finds one semester by ID; returns false if not found
    bool readById(int id, Semester& result);
    // Returns every semester, newest first
    std::vector<Semester> readAll();
    // Saves changes to an existing semester
    bool update(const Semester& semester);
    // Deletes a semester; returns false if not found or still in use
    bool remove(int id);
};