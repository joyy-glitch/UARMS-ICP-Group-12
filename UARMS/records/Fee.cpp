#include "records/Fee.h"
#include <iostream>
#include <iomanip>

Fee::Fee() {
    feeId = 0;
    studentId = 0;
    semesterId = 0;
    description = "";
    amount = 0;
    dueDate = "";
}

Fee::Fee(int feeId, int studentId, int semesterId, std::string description,
         double amount, std::string dueDate) {
    this->feeId = feeId;
    this->studentId = studentId;
    this->semesterId = semesterId;
    this->description = description;
    this->amount = amount;
    this->dueDate = dueDate;
}

void Fee::display() const {
    std::cout << std::fixed << std::setprecision(2)
              << "Fee ID: " << feeId
              << " | Student ID: " << studentId
              << " | Semester ID: " << semesterId
              << " | " << description
              << " | GHS " << amount
              << " | Due: " << dueDate << std::endl;
}
