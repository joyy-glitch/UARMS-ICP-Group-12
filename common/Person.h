#pragma once
#include <string>

class Person {
public:
    Person();

    virtual ~Person() = default;

    virtual void displayInfo() const;

    virtual std::string getRole() const = 0;

    std::string getFullName() const;

    int getPersonId() const { return personId; }
    void setPersonId(int id) { personId = id; }

    const std::string& getFirstName() const { return firstName; }
    void setFirstName(const std::string& value) { firstName = value; }

    const std::string& getLastName() const { return lastName; }
    void setLastName(const std::string& value) { lastName = value; }

    const std::string& getOtherNames() const { return otherNames; }
    void setOtherNames(const std::string& value) { otherNames = value; }

    const std::string& getGender() const { return gender; }
    void setGender(const std::string& value) { gender = value; }

    const std::string& getDateOfBirth() const { return dateOfBirth; }
    void setDateOfBirth(const std::string& value) { dateOfBirth = value; }

    const std::string& getNationality() const { return nationality; }
    void setNationality(const std::string& value) { nationality = value; }

    const std::string& getPhone() const { return phone; }
    void setPhone(const std::string& value) { phone = value; }

    const std::string& getEmail() const { return email; }
    void setEmail(const std::string& value) { email = value; }

    const std::string& getAddress() const { return address; }
    void setAddress(const std::string& value) { address = value; }

protected:
    int personId;
    std::string firstName;
    std::string lastName;
    std::string otherNames;
    std::string gender;
    std::string dateOfBirth;
    std::string nationality;
    std::string phone;
    std::string email;
    std::string address;
};
