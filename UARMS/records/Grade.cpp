#include "records/Grade.h"
#include <iostream>

Grade::Grade() {
    gradeId = 0;
    enrollmentId = 0;
    score = 0;
    letterGrade = "";
    gradedBy = 0;
    gradedOn = "";
}

Grade::Grade(int gradeId, int enrollmentId, double score, std::string letterGrade,
             int gradedBy, std::string gradedOn) {
    this->gradeId = gradeId;
    this->enrollmentId = enrollmentId;
    this->score = score;
    this->letterGrade = letterGrade;
    this->gradedBy = gradedBy;
    this->gradedOn = gradedOn;
}

void Grade::display() const {
    std::cout << "Grade ID: " << gradeId
              << " | Enrollment ID: " << enrollmentId
              << " | Score: " << score
              << " | Grade: " << letterGrade
              << " | Graded by: " << gradedBy
              << " | On: " << gradedOn << std::endl;
}
