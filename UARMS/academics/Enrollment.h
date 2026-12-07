#pragma once
#include <string>

// One course registration: a student taking a course in a semester (a row in enrollments)
class Enrollment {
public:
    // Creates an empty enrollment
    Enrollment();
    // Creates an enrollment with all its values filled in
    Enrollment(int enrollmentId, int studentId, int courseId, int semesterId, const std::string& enrolledOn);

    // Returns the enrollment ID
    int getEnrollmentId() const;
    // Returns the student's person ID
    int getStudentId() const;
    // Returns the course ID
    int getCourseId() const;
    // Returns the semester ID
    int getSemesterId() const;
    // Returns when the student registered (set by MySQL)
    std::string getEnrolledOn() const;

    // Sets the enrollment ID
    void setEnrollmentId(int enrollmentId);
    // Sets the student's person ID
    void setStudentId(int studentId);
    // Sets the course ID
    void setCourseId(int courseId);
    // Sets the semester ID
    void setSemesterId(int semesterId);
    // Sets the registration date and time
    void setEnrolledOn(const std::string& enrolledOn);

private:
    int enrollmentId;
    int studentId;
    int courseId;
    int semesterId;
    std::string enrolledOn;
};