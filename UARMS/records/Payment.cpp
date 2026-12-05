#include "records/Payment.h"
#include <iostream>
#include <iomanip>

Payment::Payment() {
    paymentId = 0;
    feeId = 0;
    amountPaid = 0;
    paymentDate = "";
    paymentMethod = "";
    reference = "";
}

Payment::Payment(int paymentId, int feeId, double amountPaid, std::string paymentDate,
                 std::string paymentMethod, std::string reference) {
    this->paymentId = paymentId;
    this->feeId = feeId;
    this->amountPaid = amountPaid;
    this->paymentDate = paymentDate;
    this->paymentMethod = paymentMethod;
    this->reference = reference;
}

void Payment::display() const {
    std::cout << std::fixed << std::setprecision(2)
              << "Payment ID: " << paymentId
              << " | Fee ID: " << feeId
              << " | GHS " << amountPaid
              << " | " << paymentDate
              << " | " << paymentMethod
              << " | Ref: " << reference << std::endl;
}
