#pragma once
#include "common/Person.h"
#include <string>

class Student : public Person {
public:
    Student();

    void displayInfo() const override;

    std::string getRole() const override { return "Student"; }

    int getProgrammeId() const { return programmeId; }
    void setProgrammeId(int id) { programmeId = id; }

    const std::string& getProgrammeName() const { return programmeName; }
    void setProgrammeName(const std::string& value) { programmeName = value; }

    int getAdmissionYear() const { return admissionYear; }
    void setAdmissionYear(int year) { admissionYear = year; }

    const std::string& getPreviousSchool() const { return previousSchool; }
    void setPreviousSchool(const std::string& value) { previousSchool = value; }

    const std::string& getGuardianName() const { return guardianName; }
    void setGuardianName(const std::string& value) { guardianName = value; }

    const std::string& getGuardianPhone() const { return guardianPhone; }
    void setGuardianPhone(const std::string& value) { guardianPhone = value; }

    const std::string& getStatus() const { return status; }
    void setStatus(const std::string& value) { status = value; }

private:
    int programmeId;
    std::string programmeName;
    int admissionYear;
    std::string previousSchool;
    std::string guardianName;
    std::string guardianPhone;
    std::string status;
};
