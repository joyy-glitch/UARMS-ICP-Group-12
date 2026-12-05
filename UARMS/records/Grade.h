#pragma once
#include <string>

// Holds one grade: the score a student got for one enrollment (one course in one semester).
class Grade {
private:
    int gradeId;
    int enrollmentId;
    double score;
    std::string letterGrade;
    int gradedBy;            // person_id of the lecturer, 0 if not known
    std::string gradedOn;

public:
    Grade();
    Grade(int gradeId, int enrollmentId, double score, std::string letterGrade,
          int gradedBy, std::string gradedOn);

    int getGradeId() const { return gradeId; }
    int getEnrollmentId() const { return enrollmentId; }
    double getScore() const { return score; }
    std::string getLetterGrade() const { return letterGrade; }
    int getGradedBy() const { return gradedBy; }
    std::string getGradedOn() const { return gradedOn; }

    void setScore(double newScore) { score = newScore; }
    void setLetterGrade(std::string newLetter) { letterGrade = newLetter; }
    void setGradedBy(int lecturerId) { gradedBy = lecturerId; }

    // Prints the grade on one line.
    void display() const;
};
