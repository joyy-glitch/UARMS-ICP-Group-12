#pragma once
#include <string>
#include <vector>

// One student on the graduating list.
struct GraduateRow {
    int studentId;
    std::string name;
    std::string programme;
    double cgpa;
    std::string className;   // e.g. First Class
};

// The graduating list: active students who have earned enough credits,
// with their CGPA and class of degree, best CGPA first.
class GraduationReport {
private:
    std::vector<GraduateRow> rows;

public:
    // Finds every student who qualifies to graduate.
    bool load();

    // Prints the graduating list.
    void print() const;
};
