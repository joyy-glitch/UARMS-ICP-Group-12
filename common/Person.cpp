#include "common/Person.h"
#include <iostream>

Person::Person()
    : personId(0)
{
}

std::string Person::getFullName() const
{
    std::string name = firstName;
    if (!otherNames.empty()) {
        name += " " + otherNames;
    }
    name += " " + lastName;
    return name;
}

void Person::displayInfo() const
{
    std::cout << "  ID            : " << personId << "\n"
              << "  Name          : " << getFullName() << "\n"
              << "  Role          : " << getRole() << "\n"
              << "  Gender        : " << gender << "\n"
              << "  Date of birth : " << dateOfBirth << "\n"
              << "  Nationality   : " << nationality << "\n"
              << "  Phone         : " << phone << "\n"
              << "  Email         : " << email << "\n"
              << "  Address       : " << (address.empty() ? "-" : address) << "\n";
}
