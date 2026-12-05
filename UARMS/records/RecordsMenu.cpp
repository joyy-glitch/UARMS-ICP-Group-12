#include "records/RecordsMenu.h"
#include "records/GradeManager.h"
#include "records/FeeManager.h"
#include "records/PaymentManager.h"
#include "records/Transcript.h"
#include "records/GraduationReport.h"
#include <iostream>
#include <string>
#include <vector>

// ---------- Input helpers ----------

// Asks until the user types a whole number.
static int readInt(const std::string& prompt) {
    std::string text;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, text);
        try {
            return std::stoi(text);
        } catch (...) {
            std::cout << "Please enter a whole number." << std::endl;
        }
    }
}

// Asks until the user types a number (decimals allowed).
static double readDouble(const std::string& prompt) {
    std::string text;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, text);
        try {
            return std::stod(text);
        } catch (...) {
            std::cout << "Please enter a number." << std::endl;
        }
    }
}

// Asks for a line of text.
static std::string readText(const std::string& prompt) {
    std::string text;
    std::cout << prompt;
    std::getline(std::cin, text);
    return text;
}

// Asks the user to pick a payment method from a list.
static std::string readPaymentMethod() {
    std::cout << "Payment method: 1. Cash  2. Bank Transfer  3. Mobile Money  4. Card" << std::endl;
    while (true) {
        int choice = readInt("Choose 1-4: ");
        if (choice == 1) return "Cash";
        if (choice == 2) return "Bank Transfer";
        if (choice == 3) return "Mobile Money";
        if (choice == 4) return "Card";
        std::cout << "Please choose 1, 2, 3 or 4." << std::endl;
    }
}

// Asks for a score and checks it is between 0 and 100.
static double readScore() {
    while (true) {
        double score = readDouble("Score (0-100): ");
        if (score >= 0 && score <= 100) {
            return score;
        }
        std::cout << "The score must be between 0 and 100." << std::endl;
    }
}

// ---------- Shared actions ----------

static void printTranscript(int studentId) {
    Transcript transcript;
    if (transcript.load(studentId)) {
        transcript.print();
    } else {
        std::cout << "No student found with ID " << studentId << "." << std::endl;
    }
}

// ---------- Admin ----------

static void addFee() {
    Fee fee;
    fee.setStudentId(readInt("Student ID: "));
    fee.setSemesterId(readInt("Semester ID: "));
    fee.setDescription(readText("Description (e.g. Tuition): "));
    fee.setAmount(readDouble("Amount (GHS): "));
    fee.setDueDate(readText("Due date (YYYY-MM-DD): "));

    FeeManager feeManager;
    if (feeManager.create(fee)) {
        std::cout << "Fee added." << std::endl;
    }
}

static void listFees() {
    FeeManager feeManager;
    std::vector<Fee> fees = feeManager.readAll();
    if (fees.empty()) {
        std::cout << "No fees yet." << std::endl;
    }
    for (size_t i = 0; i < fees.size(); i++) {
        fees[i].display();
    }
}

static void updateFee() {
    FeeManager feeManager;
    Fee fee;
    int id = readInt("Fee ID to change: ");
    if (!feeManager.readById(id, fee)) {
        std::cout << "No fee found with ID " << id << "." << std::endl;
        return;
    }
    std::cout << "Current: ";
    fee.display();
    fee.setDescription(readText("New description: "));
    fee.setAmount(readDouble("New amount (GHS): "));
    fee.setDueDate(readText("New due date (YYYY-MM-DD): "));

    if (feeManager.update(fee)) {
        std::cout << "Fee updated." << std::endl;
    }
}

static void deleteFee() {
    FeeManager feeManager;
    int id = readInt("Fee ID to delete: ");
    if (feeManager.remove(id)) {
        std::cout << "Fee deleted." << std::endl;
    } else {
        std::cout << "Nothing was deleted." << std::endl;
    }
}

static void addPayment() {
    Payment payment;
    payment.setFeeId(readInt("Fee ID being paid: "));
    payment.setAmountPaid(readDouble("Amount paid (GHS): "));
    payment.setPaymentDate(readText("Payment date (YYYY-MM-DD): "));
    payment.setPaymentMethod(readPaymentMethod());
    payment.setReference(readText("Reference (receipt or transaction number): "));

    PaymentManager paymentManager;
    if (paymentManager.create(payment)) {
        std::cout << "Payment recorded." << std::endl;
    }
}

static void listPayments() {
    PaymentManager paymentManager;
    std::vector<Payment> payments = paymentManager.readAll();
    if (payments.empty()) {
        std::cout << "No payments yet." << std::endl;
    }
    for (size_t i = 0; i < payments.size(); i++) {
        payments[i].display();
    }
}

static void updatePayment() {
    PaymentManager paymentManager;
    Payment payment;
    int id = readInt("Payment ID to change: ");
    if (!paymentManager.readById(id, payment)) {
        std::cout << "No payment found with ID " << id << "." << std::endl;
        return;
    }
    std::cout << "Current: ";
    payment.display();
    payment.setAmountPaid(readDouble("New amount paid (GHS): "));
    payment.setPaymentDate(readText("New payment date (YYYY-MM-DD): "));
    payment.setPaymentMethod(readPaymentMethod());
    payment.setReference(readText("New reference: "));

    if (paymentManager.update(payment)) {
        std::cout << "Payment updated." << std::endl;
    }
}

static void deletePayment() {
    PaymentManager paymentManager;
    int id = readInt("Payment ID to delete: ");
    if (paymentManager.remove(id)) {
        std::cout << "Payment deleted." << std::endl;
    } else {
        std::cout << "Nothing was deleted." << std::endl;
    }
}

static void listAllGrades() {
    GradeManager gradeManager;
    std::vector<Grade> grades = gradeManager.readAll();
    if (grades.empty()) {
        std::cout << "No grades yet." << std::endl;
    }
    for (size_t i = 0; i < grades.size(); i++) {
        grades[i].display();
    }
}

static void adminMenu() {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n--- Grades, Fees and Reports (Admin) ---" << std::endl;
        std::cout << "1. View all grades" << std::endl;
        std::cout << "2. Add a fee" << std::endl;
        std::cout << "3. View all fees" << std::endl;
        std::cout << "4. View one student's fees and balance" << std::endl;
        std::cout << "5. Change a fee" << std::endl;
        std::cout << "6. Delete a fee" << std::endl;
        std::cout << "7. Record a payment" << std::endl;
        std::cout << "8. View all payments" << std::endl;
        std::cout << "9. Change a payment" << std::endl;
        std::cout << "10. Delete a payment" << std::endl;
        std::cout << "11. Print a student's transcript" << std::endl;
        std::cout << "12. Print the graduating list" << std::endl;
        std::cout << "0. Back" << std::endl;
        choice = readInt("Choose: ");

        if (choice == 1) {
            listAllGrades();
        } else if (choice == 2) {
            addFee();
        } else if (choice == 3) {
            listFees();
        } else if (choice == 4) {
            FeeManager feeManager;
            feeManager.showStudentFees(readInt("Student ID: "));
        } else if (choice == 5) {
            updateFee();
        } else if (choice == 6) {
            deleteFee();
        } else if (choice == 7) {
            addPayment();
        } else if (choice == 8) {
            listPayments();
        } else if (choice == 9) {
            updatePayment();
        } else if (choice == 10) {
            deletePayment();
        } else if (choice == 11) {
            printTranscript(readInt("Student ID: "));
        } else if (choice == 12) {
            GraduationReport report;
            if (report.load()) {
                report.print();
            }
        } else if (choice != 0) {
            std::cout << "Invalid choice." << std::endl;
        }
    }
}

// ---------- Faculty ----------

static void enterGrade(int lecturerId) {
    GradeManager gradeManager;
    int enrollmentId = readInt("Enrollment ID: ");
    if (!gradeManager.isLecturerOf(lecturerId, enrollmentId)) {
        std::cout << "You can only grade students in your own courses." << std::endl;
        return;
    }
    double score = readScore();

    Grade grade(0, enrollmentId, score, "", lecturerId, "");
    if (gradeManager.create(grade)) {
        std::cout << "Grade saved as " << gradeManager.letterForScore(score) << "." << std::endl;
    }
}

static void changeGrade(int lecturerId) {
    GradeManager gradeManager;
    Grade grade;
    int gradeId = readInt("Grade ID to change: ");
    if (!gradeManager.readById(gradeId, grade)) {
        std::cout << "No grade found with ID " << gradeId << "." << std::endl;
        return;
    }
    if (!gradeManager.isLecturerOf(lecturerId, grade.getEnrollmentId())) {
        std::cout << "You can only change grades in your own courses." << std::endl;
        return;
    }
    std::cout << "Current: ";
    grade.display();
    double score = readScore();
    grade.setScore(score);
    grade.setGradedBy(lecturerId);

    if (gradeManager.update(grade)) {
        std::cout << "Grade changed to " << gradeManager.letterForScore(score) << "." << std::endl;
    }
}

static void deleteGrade(int lecturerId) {
    GradeManager gradeManager;
    Grade grade;
    int gradeId = readInt("Grade ID to delete: ");
    if (!gradeManager.readById(gradeId, grade)) {
        std::cout << "No grade found with ID " << gradeId << "." << std::endl;
        return;
    }
    if (!gradeManager.isLecturerOf(lecturerId, grade.getEnrollmentId())) {
        std::cout << "You can only delete grades in your own courses." << std::endl;
        return;
    }
    if (gradeManager.remove(gradeId)) {
        std::cout << "Grade deleted." << std::endl;
    }
}

static void facultyMenu(int lecturerId) {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n--- Grades (Faculty) ---" << std::endl;
        std::cout << "1. View students and grades in my courses" << std::endl;
        std::cout << "2. Enter a grade" << std::endl;
        std::cout << "3. Change a grade" << std::endl;
        std::cout << "4. Delete a grade" << std::endl;
        std::cout << "0. Back" << std::endl;
        choice = readInt("Choose: ");

        GradeManager gradeManager;
        if (choice == 1) {
            gradeManager.showCourseStudents(lecturerId);
        } else if (choice == 2) {
            enterGrade(lecturerId);
        } else if (choice == 3) {
            changeGrade(lecturerId);
        } else if (choice == 4) {
            deleteGrade(lecturerId);
        } else if (choice != 0) {
            std::cout << "Invalid choice." << std::endl;
        }
    }
}

// ---------- Student ----------

static void studentMenu(int studentId) {
    int choice = -1;
    while (choice != 0) {
        std::cout << "\n--- My Grades and Fees ---" << std::endl;
        std::cout << "1. View my transcript" << std::endl;
        std::cout << "2. View my fees and balance" << std::endl;
        std::cout << "0. Back" << std::endl;
        choice = readInt("Choose: ");

        if (choice == 1) {
            printTranscript(studentId);
        } else if (choice == 2) {
            FeeManager feeManager;
            feeManager.showStudentFees(studentId);
        } else if (choice != 0) {
            std::cout << "Invalid choice." << std::endl;
        }
    }
}

// ---------- Entry point called by main.cpp ----------

void recordsMenu(const User& user) {
    if (user.getRole() == "Admin") {
        adminMenu();
    } else if (user.getRole() == "Faculty") {
        facultyMenu(user.getPersonId());
    } else if (user.getRole() == "Student") {
        studentMenu(user.getPersonId());
    } else {
        std::cout << "Your role does not have access to this menu." << std::endl;
    }
}
