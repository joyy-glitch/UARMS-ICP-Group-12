#pragma once
#include <string>

// One university department, e.g. Computer Science (a row in departments)
class Department {
public:
    // Creates an empty department
    Department();
    // Creates a department with all its values filled in
    Department(int departmentId, const std::string& departmentCode, const std::string& departmentName);

    // Returns the department ID
    int getDepartmentId() const;
    // Returns the short code, e.g. CS
    std::string getDepartmentCode() const;
    // Returns the full name
    std::string getDepartmentName() const;

    // Sets the department ID
    void setDepartmentId(int departmentId);
    // Sets the short code
    void setDepartmentCode(const std::string& departmentCode);
    // Sets the full name
    void setDepartmentName(const std::string& departmentName);

private:
    int departmentId;
    std::string departmentCode;
    std::string departmentName;
};