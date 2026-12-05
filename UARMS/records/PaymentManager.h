#pragma once
#include <vector>
#include "records/Payment.h"

// Saves, reads, changes and deletes payments in the payments table.
class PaymentManager {
public:
    // Adds a new payment.
    bool create(const Payment& payment);

    // Finds one payment by its ID. Returns false if it is not found.
    bool readById(int id, Payment& result);

    // Gets every payment.
    std::vector<Payment> readAll();

    // Saves the changes to a payment.
    bool update(const Payment& payment);

    // Deletes one payment by its ID.
    bool remove(int id);
};
