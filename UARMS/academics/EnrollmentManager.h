#pragma once
#include <vector>
#include "academics/Enrollment.h"

// Handles course registration: adds, reads, updates and deletes enrollments
class EnrollmentManager {
public:
    // Registers a student for a course (only Active students; no double registration)
    bool create(const Enrollment& enrollment);
    // Finds one enrollment by ID; returns false if not found
    bool readById(int id, Enrollment& result);
    // Returns every enrollment
    std::vector<Enrollment> readAll();
    // Saves changes to an existing enrollment
    bool update(const Enrollment& enrollment);
    // Drops a registration; returns false if not found or already graded
    bool remove(int id);
    // Returns all registrations of one student (for "my courses")
    std::vector<Enrollment> readByStudent(int studentId);
    // Returns the class list for one course in one semester (for faculty)
    std::vector<Enrollment> readByCourse(int courseId, int semesterId);
    // Returns true if the student is already registered for that course that semester
    bool isRegistered(int studentId, int courseId, int semesterId);
};