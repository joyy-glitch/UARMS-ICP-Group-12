#pragma once
#include <vector>
#include "records/Fee.h"

// Saves, reads, changes and deletes fees in the fees table.
class FeeManager {
public:
    // Adds a new fee.
    bool create(const Fee& fee);

    // Finds one fee by its ID. Returns false if it is not found.
    bool readById(int id, Fee& result);

    // Gets every fee.
    std::vector<Fee> readAll();

    // Saves the changes to a fee.
    bool update(const Fee& fee);

    // Deletes one fee. Fails if payments have been made on it.
    bool remove(int id);

    // Prints one student's fees with what they have paid and what they still owe.
    void showStudentFees(int studentId);
};
