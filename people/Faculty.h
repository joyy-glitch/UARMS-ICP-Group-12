#pragma once
#include "common/Person.h"
#include <string>


class Faculty : public Person {
public:
    Faculty();


    void displayInfo() const override;


    std::string getRole() const override { return "Faculty"; }


    int getDepartmentId() const { return departmentId; }
    void setDepartmentId(int id) { departmentId = id; }


    const std::string& getDepartmentName() const { return departmentName; }
    void setDepartmentName(const std::string& value) { departmentName = value; }


    const std::string& getAcademicRank() const { return academicRank; }
    void setAcademicRank(const std::string& value) { academicRank = value; }


    const std::string& getHighestQualification() const { return highestQualification; }
    void setHighestQualification(const std::string& value) { highestQualification = value; }


    const std::string& getSpecialization() const { return specialization; }
    void setSpecialization(const std::string& value) { specialization = value; }


    const std::string& getHireDate() const { return hireDate; }
    void setHireDate(const std::string& value) { hireDate = value; }

private:
    int departmentId;
    std::string departmentName;
    std::string academicRank;
    std::string highestQualification;
    std::string specialization;
    std::string hireDate;
};
