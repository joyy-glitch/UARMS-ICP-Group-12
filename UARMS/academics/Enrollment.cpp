#include "academics/Enrollment.h"

Enrollment::Enrollment() : enrollmentId(0), studentId(0), courseId(0), semesterId(0) {}

Enrollment::Enrollment(int enrollmentId, int studentId, int courseId, int semesterId, const std::string& enrolledOn)
    : enrollmentId(enrollmentId), studentId(studentId), courseId(courseId),
    semesterId(semesterId), enrolledOn(enrolledOn) {
}

int Enrollment::getEnrollmentId() const { return enrollmentId; }
int Enrollment::getStudentId() const { return studentId; }
int Enrollment::getCourseId() const { return courseId; }
int Enrollment::getSemesterId() const { return semesterId; }
std::string Enrollment::getEnrolledOn() const { return enrolledOn; }

void Enrollment::setEnrollmentId(int enrollmentId) { this->enrollmentId = enrollmentId; }
void Enrollment::setStudentId(int studentId) { this->studentId = studentId; }
void Enrollment::setCourseId(int courseId) { this->courseId = courseId; }
void Enrollment::setSemesterId(int semesterId) { this->semesterId = semesterId; }
void Enrollment::setEnrolledOn(const std::string& enrolledOn) { this->enrolledOn = enrolledOn; }