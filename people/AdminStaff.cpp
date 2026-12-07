#include "people/AdminStaff.h"
#include <iostream>

void AdminStaff::displayInfo() const
{
    Person::displayInfo();    // personal details from the base class
    std::cout << "  Job title     : " << jobTitle << "\n"
              << "  Office        : " << (office.empty() ? "-" : office) << "\n"
              << "  Hired         : " << hireDate << "\n";
}
