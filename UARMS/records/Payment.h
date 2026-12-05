#pragma once
#include <string>

// Holds one payment made towards a fee (amount in Ghana cedis).
class Payment {
private:
    int paymentId;
    int feeId;
    double amountPaid;
    std::string paymentDate;     // YYYY-MM-DD
    std::string paymentMethod;   // Cash, Bank Transfer, Mobile Money or Card
    std::string reference;

public:
    Payment();
    Payment(int paymentId, int feeId, double amountPaid, std::string paymentDate,
            std::string paymentMethod, std::string reference);

    int getPaymentId() const { return paymentId; }
    int getFeeId() const { return feeId; }
    double getAmountPaid() const { return amountPaid; }
    std::string getPaymentDate() const { return paymentDate; }
    std::string getPaymentMethod() const { return paymentMethod; }
    std::string getReference() const { return reference; }

    void setFeeId(int id) { feeId = id; }
    void setAmountPaid(double amount) { amountPaid = amount; }
    void setPaymentDate(std::string date) { paymentDate = date; }
    void setPaymentMethod(std::string method) { paymentMethod = method; }
    void setReference(std::string ref) { reference = ref; }

    // Prints the payment on one line.
    void display() const;
};
