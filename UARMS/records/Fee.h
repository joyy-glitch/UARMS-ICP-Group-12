#pragma once
#include <string>

// Holds one fee billed to a student for a semester (amount in Ghana cedis).
class Fee {
private:
    int feeId;
    int studentId;
    int semesterId;
    std::string description;
    double amount;
    std::string dueDate;     // YYYY-MM-DD

public:
    Fee();
    Fee(int feeId, int studentId, int semesterId, std::string description,
        double amount, std::string dueDate);

    int getFeeId() const { return feeId; }
    int getStudentId() const { return studentId; }
    int getSemesterId() const { return semesterId; }
    std::string getDescription() const { return description; }
    double getAmount() const { return amount; }
    std::string getDueDate() const { return dueDate; }

    void setStudentId(int id) { studentId = id; }
    void setSemesterId(int id) { semesterId = id; }
    void setDescription(std::string text) { description = text; }
    void setAmount(double newAmount) { amount = newAmount; }
    void setDueDate(std::string date) { dueDate = date; }

    // Prints the fee on one line.
    void display() const;
};
