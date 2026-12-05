#pragma once
#include <string>
#include <vector>

// One graded course on a transcript.
struct TranscriptLine {
    std::string semester;
    std::string courseCode;
    std::string courseTitle;
    double credits;
    double score;
    std::string letterGrade;
    double gradePoint;
};

// A student's academic transcript: every graded course, GPA per semester and CGPA.
class Transcript {
private:
    int studentId;
    std::string studentName;
    std::string programmeName;
    std::vector<TranscriptLine> lines;

public:
    Transcript();

    // Loads the student's details and graded courses. Returns false if the student is not found.
    bool load(int studentId);

    // Works out the CGPA: sum of (grade point x credits) / sum of credits.
    double calculateCgpa() const;

    // Prints the transcript, semester by semester.
    void print() const;
};
