#pragma once
#include <vector>
#include "academics/Programme.h"

// Adds, reads, updates and deletes programmes in the database
class ProgrammeManager {
public:
    // Adds a new programme (MySQL creates the ID)
    bool create(const Programme& programme);
    // Finds one programme by ID; returns false if not found
    bool readById(int id, Programme& result);
    // Returns every programme, sorted by name
    std::vector<Programme> readAll();
    // Saves changes to an existing programme
    bool update(const Programme& programme);
    // Deletes a programme; returns false if not found or students are in it
    bool remove(int id);
};