#pragma once
#include <string>

class User {
public:
    User();

    bool isAdmin() const { return role == "Admin"; }

    bool isFaculty() const { return role == "Faculty"; }

    bool isStudent() const { return role == "Student"; }

    int getUserId() const { return userId; }
    void setUserId(int id) { userId = id; }

    
    int getPersonId() const { return personId; }
    void setPersonId(int id) { personId = id; }

   
    const std::string& getUsername() const { return username; }
    void setUsername(const std::string& value) { username = value; }

    const std::string& getPassword() const { return password; }
    void setPassword(const std::string& value) { password = value; }

    const std::string& getRole() const { return role; }
    void setRole(const std::string& value) { role = value; }

    bool getIsActive() const { return isActive; }
    void setIsActive(bool value) { isActive = value; }

    const std::string& getFullName() const { return fullName; }
    void setFullName(const std::string& value) { fullName = value; }

    void clearPassword() { password.clear(); }

private:
    int userId;
    int personId;
    std::string username;
    std::string password;
    std::string role;
    bool isActive;
    std::string fullName;
};
