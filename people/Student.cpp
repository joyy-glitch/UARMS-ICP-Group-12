#include "people/Student.h"
#include <iostream>

Student::Student()
    : programmeId(0), admissionYear(0), status("Active")
{
}

void Student::displayInfo() const
{
    Person::displayInfo();    // personal details from the base class
    std::cout << "  Programme     : " << programmeId
              << (programmeName.empty() ? "" : " - " + programmeName) << "\n"
              << "  Admitted      : " << admissionYear << "\n"
              << "  Prev. school  : " << (previousSchool.empty() ? "-" : previousSchool) << "\n"
              << "  Guardian      : " << (guardianName.empty() ? "-" : guardianName) << "\n"
              << "  Guardian phone: " << (guardianPhone.empty() ? "-" : guardianPhone) << "\n"
              << "  Status        : " << status << "\n";
}
