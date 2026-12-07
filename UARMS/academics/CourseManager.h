#pragma once
#include <vector>
#include "academics/Course.h"

// Adds, reads, updates and deletes courses in the database
class CourseManager {
public:
    // Adds a new course (MySQL creates the ID)
    bool create(const Course& course);
    // Finds one course by ID; returns false if not found
    bool readById(int id, Course& result);
    // Returns every course, sorted by code
    std::vector<Course> readAll();
    // Saves changes to an existing course
    bool update(const Course& course);
    // Deletes a course; returns false if not found or students are registered
    bool remove(int id);
    // Returns only the courses taught by one lecturer (for the faculty menu)
    std::vector<Course> readByLecturer(int lecturerId);
};