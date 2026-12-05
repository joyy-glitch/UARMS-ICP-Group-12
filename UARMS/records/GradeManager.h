#pragma once
#include <string>
#include <vector>
#include "records/Grade.h"

// Saves, reads, changes and deletes grades in the grades table.
class GradeManager {
public:
    // Adds a new grade. The letter grade is worked out from the score.
    bool create(const Grade& grade);

    // Finds one grade by its ID. Returns false if it is not found.
    bool readById(int id, Grade& result);

    // Gets every grade.
    std::vector<Grade> readAll();

    // Saves a changed score. The letter grade is worked out again.
    bool update(const Grade& grade);

    // Deletes one grade by its ID.
    bool remove(int id);

    // Looks up the letter grade for a score in grade_scale. Returns "" if none matches.
    std::string letterForScore(double score);

    // Returns true if this enrollment belongs to a course taught by this lecturer.
    bool isLecturerOf(int lecturerId, int enrollmentId);

    // Prints every student in this lecturer's courses with their grade so far.
    void showCourseStudents(int lecturerId);
};
