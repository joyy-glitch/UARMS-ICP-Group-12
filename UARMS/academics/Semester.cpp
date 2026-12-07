#include "academics/Semester.h"

Semester::Semester() : semesterId(0) {}

Semester::Semester(int semesterId, const std::string& semesterName, const std::string& academicYear,
    const std::string& startDate, const std::string& endDate)
    : semesterId(semesterId), semesterName(semesterName), academicYear(academicYear),
    startDate(startDate), endDate(endDate) {
}

int Semester::getSemesterId() const { return semesterId; }
std::string Semester::getSemesterName() const { return semesterName; }
std::string Semester::getAcademicYear() const { return academicYear; }
std::string Semester::getStartDate() const { return startDate; }
std::string Semester::getEndDate() const { return endDate; }

void Semester::setSemesterId(int semesterId) { this->semesterId = semesterId; }
void Semester::setSemesterName(const std::string& semesterName) { this->semesterName = semesterName; }
void Semester::setAcademicYear(const std::string& academicYear) { this->academicYear = academicYear; }
void Semester::setStartDate(const std::string& startDate) { this->startDate = startDate; }
void Semester::setEndDate(const std::string& endDate) { this->endDate = endDate; }