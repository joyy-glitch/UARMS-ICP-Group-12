#include "records/PaymentManager.h"
#include "common/DBConnection.h"
#include <mysql/jdbc.h>
#include <iostream>
#include <memory>

// Turns the current row of a query into a Payment object.
static Payment paymentFromRow(sql::ResultSet* rs) {
    std::string paymentDate = rs->getString("payment_date");
    std::string method = rs->getString("payment_method");
    std::string reference = "";
    if (!rs->isNull("reference")) {
        reference = rs->getString("reference");
    }
    return Payment(rs->getInt("payment_id"), rs->getInt("fee_id"), rs->getDouble("amount_paid"),
                   paymentDate, method, reference);
}

bool PaymentManager::create(const Payment& payment) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "INSERT INTO payments (fee_id, amount_paid, payment_date, payment_method, reference) "
            "VALUES (?, ?, ?, ?, ?)"));
        ps->setInt(1, payment.getFeeId());
        ps->setDouble(2, payment.getAmountPaid());
        ps->setString(3, payment.getPaymentDate());
        ps->setString(4, payment.getPaymentMethod());
        ps->setString(5, payment.getReference());
        ps->executeUpdate();
        return true;
    } catch (sql::SQLException& e) {
        if (e.getErrorCode() == 1452) {
            std::cout << "That fee ID does not exist." << std::endl;
        } else {
            std::cout << "Database error: " << e.what() << std::endl;
        }
        return false;
    }
}

bool PaymentManager::readById(int id, Payment& result) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "SELECT payment_id, fee_id, amount_paid, payment_date, payment_method, reference "
            "FROM payments WHERE payment_id = ?"));
        ps->setInt(1, id);
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        if (rs->next()) {
            result = paymentFromRow(rs.get());
            return true;
        }
        return false;
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
        return false;
    }
}

std::vector<Payment> PaymentManager::readAll() {
    std::vector<Payment> payments;
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "SELECT payment_id, fee_id, amount_paid, payment_date, payment_method, reference "
            "FROM payments ORDER BY payment_id"));
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        while (rs->next()) {
            payments.push_back(paymentFromRow(rs.get()));
        }
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
    }
    return payments;
}

bool PaymentManager::update(const Payment& payment) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "UPDATE payments SET fee_id = ?, amount_paid = ?, payment_date = ?, "
            "payment_method = ?, reference = ? WHERE payment_id = ?"));
        ps->setInt(1, payment.getFeeId());
        ps->setDouble(2, payment.getAmountPaid());
        ps->setString(3, payment.getPaymentDate());
        ps->setString(4, payment.getPaymentMethod());
        ps->setString(5, payment.getReference());
        ps->setInt(6, payment.getPaymentId());
        return ps->executeUpdate() > 0;
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
        return false;
    }
}

bool PaymentManager::remove(int id) {
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(
            "DELETE FROM payments WHERE payment_id = ?"));
        ps->setInt(1, id);
        return ps->executeUpdate() > 0;
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
        return false;
    }
}
