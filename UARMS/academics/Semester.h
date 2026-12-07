#pragma once
#include <string>

// One semester, e.g. Fall 2026 (a row in semesters)
class Semester {
public:
    // Creates an empty semester
    Semester();
    // Creates a semester with all its values filled in
    Semester(int semesterId, const std::string& semesterName, const std::string& academicYear,
        const std::string& startDate, const std::string& endDate);

    // Returns the semester ID
    int getSemesterId() const;
    // Returns the name, e.g. Fall 2026
    std::string getSemesterName() const;
    // Returns the academic year, e.g. 2026/2027
    std::string getAcademicYear() const;
    // Returns the start date (YYYY-MM-DD)
    std::string getStartDate() const;
    // Returns the end date (YYYY-MM-DD)
    std::string getEndDate() const;

    // Sets the semester ID
    void setSemesterId(int semesterId);
    // Sets the name
    void setSemesterName(const std::string& semesterName);
    // Sets the academic year
    void setAcademicYear(const std::string& academicYear);
    // Sets the start date
    void setStartDate(const std::string& startDate);
    // Sets the end date
    void setEndDate(const std::string& endDate);

private:
    int semesterId;
    std::string semesterName;
    std::string academicYear;
    std::string startDate;
    std::string endDate;
};