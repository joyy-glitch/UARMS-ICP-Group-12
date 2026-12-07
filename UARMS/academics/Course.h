#pragma once
#include <string>

// One course, e.g. CS313 Intermediate Computer Programming (a row in courses)
class Course {
public:
    // Creates an empty course
    Course();
    // Creates a course with all its values filled in (lecturerId 0 = no lecturer yet)
    Course(int courseId, const std::string& courseCode, const std::string& courseTitle,
        double credits, int departmentId, int lecturerId);

    // Returns the course ID
    int getCourseId() const;
    // Returns the course code, e.g. CS313
    std::string getCourseCode() const;
    // Returns the course title
    std::string getCourseTitle() const;
    // Returns the number of credits
    double getCredits() const;
    // Returns the ID of the department that offers it
    int getDepartmentId() const;
    // Returns the lecturer's person ID (0 if none assigned)
    int getLecturerId() const;

    // Sets the course ID
    void setCourseId(int courseId);
    // Sets the course code
    void setCourseCode(const std::string& courseCode);
    // Sets the course title
    void setCourseTitle(const std::string& courseTitle);
    // Sets the number of credits
    void setCredits(double credits);
    // Sets the department ID
    void setDepartmentId(int departmentId);
    // Sets the lecturer's person ID (0 for none)
    void setLecturerId(int lecturerId);

private:
    int courseId;
    std::string courseCode;
    std::string courseTitle;
    double credits;
    int departmentId;
    int lecturerId;
};