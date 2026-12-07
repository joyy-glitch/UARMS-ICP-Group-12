#include "academics/Course.h"

Course::Course() : courseId(0), credits(1.0), departmentId(0), lecturerId(0) {}

Course::Course(int courseId, const std::string& courseCode, const std::string& courseTitle,
    double credits, int departmentId, int lecturerId)
    : courseId(courseId), courseCode(courseCode), courseTitle(courseTitle),
    credits(credits), departmentId(departmentId), lecturerId(lecturerId) {
}

int Course::getCourseId() const { return courseId; }
std::string Course::getCourseCode() const { return courseCode; }
std::string Course::getCourseTitle() const { return courseTitle; }
double Course::getCredits() const { return credits; }
int Course::getDepartmentId() const { return departmentId; }
int Course::getLecturerId() const { return lecturerId; }

void Course::setCourseId(int courseId) { this->courseId = courseId; }
void Course::setCourseCode(const std::string& courseCode) { this->courseCode = courseCode; }
void Course::setCourseTitle(const std::string& courseTitle) { this->courseTitle = courseTitle; }
void Course::setCredits(double credits) { this->credits = credits; }
void Course::setDepartmentId(int departmentId) { this->departmentId = departmentId; }
void Course::setLecturerId(int lecturerId) { this->lecturerId = lecturerId; }