#include "records/FeeManager.h"
#include "common/DBConnection.h"
#include <mysql/jdbc.h>
#include <iostream>
#include <iomanip>
#include <memory>

// Turns the current row of a query into a Fee object.
static Fee feeFromRow(sql::ResultSet* rs) {
    std::string description = rs->getString("description");
    std::string dueDate = rs->getString("due_date");
    return Fee(rs->getInt("fee_id"), rs->getInt("student_id"), rs->getInt("semester_id"),
               description, rs->getDouble("amount"), dueDate);
}

bool FeeManager::create(const Fee& fee) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "INSERT INTO fees (student_id, semester_id, description, amount, due_date) "
            "VALUES (?, ?, ?, ?, ?)"));
        ps->setInt(1, fee.getStudentId());
        ps->setInt(2, fee.getSemesterId());
        ps->setString(3, fee.getDescription());
        ps->setDouble(4, fee.getAmount());
        ps->setString(5, fee.getDueDate());
        ps->executeUpdate();
        return true;
    } catch (sql::SQLException& e) {
        if (e.getErrorCode() == 1452) {
            std::cout << "That student ID or semester ID does not exist." << std::endl;
        } else {
            std::cout << "Database error: " << e.what() << std::endl;
        }
        return false;
    }
}

bool FeeManager::readById(int id, Fee& result) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "SELECT fee_id, student_id, semester_id, description, amount, due_date "
            "FROM fees WHERE fee_id = ?"));
        ps->setInt(1, id);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        if (rs->next()) {
            result = feeFromRow(rs.get());
            return true;
        }
        return false;
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
        return false;
    }
}

std::vector<Fee> FeeManager::readAll() {
    std::vector<Fee> fees;
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "SELECT fee_id, student_id, semester_id, description, amount, due_date "
            "FROM fees ORDER BY fee_id"));
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        while (rs->next()) {
            fees.push_back(feeFromRow(rs.get()));
        }
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
    }
    return fees;
}

bool FeeManager::update(const Fee& fee) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "UPDATE fees SET student_id = ?, semester_id = ?, description = ?, amount = ?, "
            "due_date = ? WHERE fee_id = ?"));
        ps->setInt(1, fee.getStudentId());
        ps->setInt(2, fee.getSemesterId());
        ps->setString(3, fee.getDescription());
        ps->setDouble(4, fee.getAmount());
        ps->setString(5, fee.getDueDate());
        ps->setInt(6, fee.getFeeId());
        return ps->executeUpdate() > 0;
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
        return false;
    }
}

bool FeeManager::remove(int id) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "DELETE FROM fees WHERE fee_id = ?"));
        ps->setInt(1, id);
        return ps->executeUpdate() > 0;
    } catch (sql::SQLException& e) {
        if (e.getErrorCode() == 1451) {
            std::cout << "Cannot delete this fee because payments have been made on it." << std::endl;
        } else {
            std::cout << "Database error: " << e.what() << std::endl;
        }
        return false;
    }
}

void FeeManager::showStudentFees(int studentId) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "SELECT f.fee_id, s.semester_name, f.description, f.amount, f.due_date, "
            "COALESCE(SUM(p.amount_paid), 0) AS paid "
            "FROM fees f "
            "JOIN semesters s ON s.semester_id = f.semester_id "
            "LEFT JOIN payments p ON p.fee_id = f.fee_id "
            "WHERE f.student_id = ? "
            "GROUP BY f.fee_id, s.semester_name, f.description, f.amount, f.due_date "
            "ORDER BY f.due_date"));
        ps->setInt(1, studentId);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());

        std::cout << std::fixed << std::setprecision(2) << std::left
                  << std::setw(8) << "Fee ID" << std::setw(18) << "Semester"
                  << std::setw(20) << "Description" << std::setw(12) << "Due"
                  << std::setw(12) << "Amount" << std::setw(12) << "Paid" << "Balance" << std::endl;

        double totalBalance = 0;
        int count = 0;
        while (rs->next()) {
            std::string semester = rs->getString("semester_name");
            std::string description = rs->getString("description");
            std::string dueDate = rs->getString("due_date");
            double amount = rs->getDouble("amount");
            double paid = rs->getDouble("paid");
            double balance = amount - paid;
            totalBalance = totalBalance + balance;

            std::cout << std::left
                      << std::setw(8) << rs->getInt("fee_id") << std::setw(18) << semester
                      << std::setw(20) << description << std::setw(12) << dueDate
                      << std::setw(12) << amount << std::setw(12) << paid << balance << std::endl;
            count++;
        }

        if (count == 0) {
            std::cout << "No fees found for this student." << std::endl;
        } else {
            std::cout << "Total balance owed: GHS " << totalBalance << std::endl;
        }
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
    }
}
