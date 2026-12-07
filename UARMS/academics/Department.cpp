#include "academics/Department.h"

Department::Department() : departmentId(0) {}

Department::Department(int departmentId, const std::string& departmentCode, const std::string& departmentName)
    : departmentId(departmentId), departmentCode(departmentCode), departmentName(departmentName) {
}

int Department::getDepartmentId() const { return departmentId; }
std::string Department::getDepartmentCode() const { return departmentCode; }
std::string Department::getDepartmentName() const { return departmentName; }

void Department::setDepartmentId(int departmentId) { this->departmentId = departmentId; }
void Department::setDepartmentCode(const std::string& departmentCode) { this->departmentCode = departmentCode; }
void Department::setDepartmentName(const std::string& departmentName) { this->departmentName = departmentName; }