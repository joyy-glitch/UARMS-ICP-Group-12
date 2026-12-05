#include "records/GraduationReport.h"
#include "common/DBConnection.h"
#include <mysql/jdbc.h>
#include <iostream>
#include <iomanip>
#include <memory>

bool GraduationReport::load() {
    rows.clear();

    // One query does all the work inside MySQL, so it stays fast with 10,000+ students:
    // - the inner part works out each active student's CGPA and the credits they passed
    // - only students who passed at least their programme's required credits are kept
    // - degree_classes gives the class of degree for each CGPA
    std::string query =
        "SELECT t.person_id, t.first_name, t.last_name, t.programme_name, t.cgpa, d.class_name "
        "FROM ( "
        "  SELECT p.person_id, p.first_name, p.last_name, pr.programme_name, "
        "         ROUND(SUM(gs.grade_point * c.credits) / SUM(c.credits), 2) AS cgpa, "
        "         SUM(CASE WHEN gs.grade_point > 0 THEN c.credits ELSE 0 END) AS earned, "
        "         pr.required_credits "
        "  FROM students s "
        "  JOIN persons p ON p.person_id = s.person_id "
        "  JOIN programmes pr ON pr.programme_id = s.programme_id "
        "  JOIN enrollments e ON e.student_id = s.person_id "
        "  JOIN grades g ON g.enrollment_id = e.enrollment_id "
        "  JOIN grade_scale gs ON gs.letter_grade = g.letter_grade "
        "  JOIN courses c ON c.course_id = e.course_id "
        "  WHERE s.status = 'Active' "
        "  GROUP BY p.person_id, p.first_name, p.last_name, pr.programme_name, pr.required_credits "
        ") t "
        "JOIN degree_classes d ON t.cgpa BETWEEN d.min_gpa AND d.max_gpa "
        "WHERE t.earned >= t.required_credits "
        "ORDER BY t.cgpa DESC, t.last_name";

    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> ps(con->prepareStatement(query));
        std::unique_ptr<sql::ResultSet> rs(ps->executeQuery());
        while (rs->next()) {
            GraduateRow row;
            std::string firstName = rs->getString("first_name");
            std::string lastName = rs->getString("last_name");
            row.studentId = rs->getInt("person_id");
            row.name = firstName + " " + lastName;
            row.programme = rs->getString("programme_name");
            row.cgpa = rs->getDouble("cgpa");
            row.className = rs->getString("class_name");
            rows.push_back(row);
        }
        return true;
    } catch (sql::SQLException& e) {
        std::cout << "Database error: " << e.what() << std::endl;
        return false;
    }
}

void GraduationReport::print() const {
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n=================== GRADUATING LIST ===================" << std::endl;

    if (rows.empty()) {
        std::cout << "No students qualify to graduate yet." << std::endl;
        return;
    }

    std::cout << std::left << std::setw(10) << "ID" << std::setw(25) << "Name"
              << std::setw(30) << "Programme" << std::setw(8) << "CGPA" << "Class" << std::endl;

    for (size_t i = 0; i < rows.size(); i++) {
        std::cout << std::left << std::setw(10) << rows[i].studentId
                  << std::setw(25) << rows[i].name
                  << std::setw(30) << rows[i].programme
                  << std::setw(8) << rows[i].cgpa
                  << rows[i].className << std::endl;
    }
    std::cout << "\nTotal graduating: " << rows.size() << std::endl;
}
