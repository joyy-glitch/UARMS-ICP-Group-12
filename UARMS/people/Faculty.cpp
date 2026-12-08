#include "people/Faculty.h"
#include <iostream>

Faculty::Faculty()
    : departmentId(0)
{
}

void Faculty::displayInfo() const
{
    Person::displayInfo();    // personal details from the base class
    std::cout << "  Department    : " << departmentId
              << (departmentName.empty() ? "" : " - " + departmentName) << "\n"
              << "  Rank          : " << academicRank << "\n"
              << "  Qualification : " << highestQualification << "\n"
              << "  Specialization: " << (specialization.empty() ? "-" : specialization) << "\n"
              << "  Hired         : " << hireDate << "\n";
}
