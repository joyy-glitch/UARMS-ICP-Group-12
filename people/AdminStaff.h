#pragma once
#include "common/Person.h"
#include <string>


class AdminStaff : public Person {
public:
    AdminStaff() = default;

    void displayInfo() const override;

    std::string getRole() const override { return "Admin"; }

    const std::string& getJobTitle() const { return jobTitle; }
    void setJobTitle(const std::string& value) { jobTitle = value; }


    const std::string& getOffice() const { return office; }
    void setOffice(const std::string& value) { office = value; }

    const std::string& getHireDate() const { return hireDate; }
    void setHireDate(const std::string& value) { hireDate = value; }

private:
    std::string jobTitle;
    std::string office;
    std::string hireDate;
};
