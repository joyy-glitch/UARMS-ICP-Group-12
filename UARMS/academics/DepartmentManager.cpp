#include "academics/DepartmentManager.h"
#include "common/DBConnection.h"
#include <iostream>
#include <memory>

bool DepartmentManager::create(const Department& department) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "INSERT INTO departments (department_code, department_name) VALUES (?, ?)"));
        ps->setString(1, department.getDepartmentCode());
        ps->setString(2, department.getDepartmentName());
        ps->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        if (e.getErrorCode() == 1062)
            std::cout << "A department with that code or name already exists.\n";
        std::cout << "Database error: " << e.what() << "\n";
        return false;
    }
}

bool DepartmentManager::readById(int id, Department& result) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "SELECT department_id, department_code, department_name FROM departments WHERE department_id = ?"));
        ps->setInt(1, id);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        if (!rs->next()) return false;
        result.setDepartmentId(rs->getInt("department_id"));
        result.setDepartmentCode(rs->getString("department_code"));
        result.setDepartmentName(rs->getString("department_name"));
        return true;
    }
    catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << "\n";
        return false;
    }
}

std::vector<Department> DepartmentManager::readAll() {
    std::vector<Department> list;
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "SELECT department_id, department_code, department_name FROM departments ORDER BY department_name"));
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        while (rs->next()) {
            list.push_back(Department(rs->getInt("department_id"),
                rs->getString("department_code"),
                rs->getString("department_name")));
        }
    }
    catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << "\n";
    }
    return list;
}

bool DepartmentManager::update(const Department& department) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "UPDATE departments SET department_code = ?, department_name = ? WHERE department_id = ?"));
        ps->setString(1, department.getDepartmentCode());
        ps->setString(2, department.getDepartmentName());
        ps->setInt(3, department.getDepartmentId());
        ps->executeUpdate();
        return true;
    }
    catch (sql::SQLException& e) {
        if (e.getErrorCode() == 1062)
            std::cout << "Another department already uses that code or name.\n";
        std::cout << "Database error: " << e.what() << "\n";
        return false;
    }
}

bool DepartmentManager::remove(int id) {
    try {
        std::unique_ptr<sql::PreparedStatement> ps(DBConnection::get()->prepareStatement(
            "DELETE FROM departments WHERE department_id = ?"));
        ps->setInt(1, id);
        return ps->executeUpdate() > 0;
    }
    catch (sql::SQLException& e) {
        if (e.getErrorCode() == 1451)
            std::cout << "Can't delete: programmes, courses or staff still belong to this department.\n";
        std::cout << "Database error: " << e.what() << "\n";
        return false;
    }
}