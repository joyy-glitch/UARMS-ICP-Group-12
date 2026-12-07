#include "academics/AcademicsMenu.h"
#include "academics/DepartmentManager.h"
#include "academics/ProgrammeManager.h"
#include "academics/SemesterManager.h"
#include "academics/CourseManager.h"
#include "academics/EnrollmentManager.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

// ================= Input helpers =================

// Shows a prompt and reads a whole line of text
static std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string text;
    std::getline(std::cin, text);
    return text;
}

// Keeps asking until the user types something (not empty)
static std::string readRequired(const std::string& prompt) {
    std::string text = readLine(prompt);
    while (text.empty()) text = readLine("This can't be empty. " + prompt);
    return text;
}

// Turns text into a whole number; returns false if it isn't one
static bool toInt(const std::string& text, int& value) {
    try {
        size_t used = 0;
        value = std::stoi(text, &used);
        return used == text.size();
    }
    catch (...) {
        return false;
    }
}

// Turns text into a decimal number; returns false if it isn't one
static bool toDouble(const std::string& text, double& value) {
    try {
        size_t used = 0;
        value = std::stod(text, &used);
        return used == text.size();
    }
    catch (...) {
        return false;
    }
}

// Keeps asking until the user types a whole number
static int readInt(const std::string& prompt) {
    int value;
    while (!toInt(readLine(prompt), value)) std::cout << "Please type a whole number.\n";
    return value;
}

// Keeps asking until the user types a number (decimals allowed)
static double readDouble(const std::string& prompt) {
    double value;
    while (!toDouble(readLine(prompt), value)) std::cout << "Please type a number.\n";
    return value;
}

// Shows the current value in brackets; pressing Enter keeps it
static std::string editText(const std::string& label, const std::string& current) {
    std::string text = readLine(label + " [" + current + "]: ");
    return text.empty() ? current : text;
}

// Like editText, for whole numbers
static int editInt(const std::string& label, int current) {
    while (true) {
        std::string text = readLine(label + " [" + std::to_string(current) + "]: ");
        int value;
        if (text.empty()) return current;
        if (toInt(text, value)) return value;
        std::cout << "Please type a whole number.\n";
    }
}

// Like editText, for decimal numbers
static double editDouble(const std::string& label, double current) {
    std::ostringstream shown;
    shown << current;
    while (true) {
        std::string text = readLine(label + " [" + shown.str() + "]: ");
        double value;
        if (text.empty()) return current;
        if (toDouble(text, value)) return value;
        std::cout << "Please type a number.\n";
    }
}

// Asks a yes/no question; returns true only for Y
static bool confirm(const std::string& question) {
    std::string answer = readLine(question + " (Y/N): ");
    return answer == "Y" || answer == "y";
}

// Prints the List/Add/Edit/Delete menu and returns the choice
static int crudChoice(const std::string& title) {
    std::cout << "\n--- " << title << " ---\n"
        << "1. List\n2. Add\n3. Edit\n4. Delete\n0. Back\n";
    return readInt("Choose: ");
}

// ================= Lists (tables on screen) =================

// Prints all departments
static void listDepartments() {
    DepartmentManager manager;
    std::cout << "\n" << std::left << std::setw(5) << "ID" << std::setw(8) << "Code" << "Name\n";
    for (const Department& d : manager.readAll())
        std::cout << std::setw(5) << d.getDepartmentId() << std::setw(8) << d.getDepartmentCode()
        << d.getDepartmentName() << "\n";
}

// Prints all programmes
static void listProgrammes() {
    ProgrammeManager manager;
    std::cout << "\n" << std::left << std::setw(5) << "ID" << std::setw(35) << "Name" << std::setw(7) << "Type"
        << std::setw(6) << "Dept" << std::setw(7) << "Years" << "Credits\n";
    for (const Programme& p : manager.readAll())
        std::cout << std::setw(5) << p.getProgrammeId() << std::setw(35) << p.getProgrammeName()
        << std::setw(7) << p.getDegreeType() << std::setw(6) << p.getDepartmentId()
        << std::setw(7) << p.getDurationYears() << p.getRequiredCredits() << "\n";
}

// Prints all semesters
static void listSemesters() {
    SemesterManager manager;
    std::cout << "\n" << std::left << std::setw(5) << "ID" << std::setw(14) << "Name" << std::setw(12) << "Year"
        << std::setw(13) << "Start" << "End\n";
    for (const Semester& s : manager.readAll())
        std::cout << std::setw(5) << s.getSemesterId() << std::setw(14) << s.getSemesterName()
        << std::setw(12) << s.getAcademicYear() << std::setw(13) << s.getStartDate()
        << s.getEndDate() << "\n";
}

// Prints the courses in the list given
static void listCourses(const std::vector<Course>& courses) {
    if (courses.empty()) {
        std::cout << "No courses found.\n";
        return;
    }
    std::cout << "\n" << std::left << std::setw(5) << "ID" << std::setw(9) << "Code" << std::setw(40) << "Title"
        << std::setw(9) << "Credits" << std::setw(6) << "Dept" << "Lecturer\n";
    for (const Course& c : courses)
        std::cout << std::setw(5) << c.getCourseId() << std::setw(9) << c.getCourseCode()
        << std::setw(40) << c.getCourseTitle().substr(0, 38) << std::setw(9) << c.getCredits()
        << std::setw(6) << c.getDepartmentId()
        << (c.getLecturerId() == 0 ? std::string("none") : std::to_string(c.getLecturerId())) << "\n";
}

// Returns "CS313 Intermediate ..." for a course ID
static std::string courseText(int courseId) {
    CourseManager manager;
    Course c;
    if (manager.readById(courseId, c)) return (c.getCourseCode() + " " + c.getCourseTitle()).substr(0, 43);
    return "Course " + std::to_string(courseId);
}

// Returns "Fall 2026" for a semester ID
static std::string semesterText(int semesterId) {
    SemesterManager manager;
    Semester s;
    if (manager.readById(semesterId, s)) return s.getSemesterName();
    return "Semester " + std::to_string(semesterId);
}

// Prints the registrations in the list given
static void listEnrollments(const std::vector<Enrollment>& list) {
    if (list.empty()) {
        std::cout << "No registrations found.\n";
        return;
    }
    std::cout << "\n" << std::left << std::setw(6) << "ID" << std::setw(10) << "Student" << std::setw(45) << "Course"
        << std::setw(14) << "Semester" << "Registered on\n";
    for (const Enrollment& e : list)
        std::cout << std::setw(6) << e.getEnrollmentId() << std::setw(10) << e.getStudentId()
        << std::setw(45) << courseText(e.getCourseId()) << std::setw(14) << semesterText(e.getSemesterId())
        << e.getEnrolledOn() << "\n";
}

// ================= Admin: manage each table =================

// List, add, edit and delete departments
static void manageDepartments() {
    DepartmentManager manager;
    while (true) {
        int choice = crudChoice("Departments");
        if (choice == 0) return;
        if (choice == 1) {
            listDepartments();
        }
        else if (choice == 2) {
            Department d;
            d.setDepartmentCode(readRequired("Code (e.g. CS): "));
            d.setDepartmentName(readRequired("Name: "));
            if (manager.create(d)) std::cout << "Department added.\n";
        }
        else if (choice == 3) {
            listDepartments();
            Department d;
            if (!manager.readById(readInt("ID to edit: "), d)) { std::cout << "Not found.\n"; continue; }
            std::cout << "(Press Enter to keep the value in brackets)\n";
            d.setDepartmentCode(editText("Code", d.getDepartmentCode()));
            d.setDepartmentName(editText("Name", d.getDepartmentName()));
            if (manager.update(d)) std::cout << "Department updated.\n";
        }
        else if (choice == 4) {
            listDepartments();
            int id = readInt("ID to delete: ");
            if (confirm("Delete department " + std::to_string(id) + "?")) {
                if (manager.remove(id)) std::cout << "Department deleted.\n";
                else std::cout << "Nothing was deleted.\n";
            }
        }
    }
}

// List, add, edit and delete programmes
static void manageProgrammes() {
    ProgrammeManager manager;
    while (true) {
        int choice = crudChoice("Programmes");
        if (choice == 0) return;
        if (choice == 1) {
            listProgrammes();
        }
        else if (choice == 2) {
            listDepartments();
            Programme p;
            p.setDepartmentId(readInt("Department ID: "));
            p.setProgrammeName(readRequired("Programme name: "));
            p.setDegreeType(readRequired("Degree type (e.g. BSc): "));
            p.setDurationYears(readInt("Duration in years: "));
            p.setRequiredCredits(readDouble("Credits needed to graduate: "));
            if (manager.create(p)) std::cout << "Programme added.\n";
        }
        else if (choice == 3) {
            listProgrammes();
            Programme p;
            if (!manager.readById(readInt("ID to edit: "), p)) { std::cout << "Not found.\n"; continue; }
            std::cout << "(Press Enter to keep the value in brackets)\n";
            p.setDepartmentId(editInt("Department ID", p.getDepartmentId()));
            p.setProgrammeName(editText("Programme name", p.getProgrammeName()));
            p.setDegreeType(editText("Degree type", p.getDegreeType()));
            p.setDurationYears(editInt("Duration in years", p.getDurationYears()));
            p.setRequiredCredits(editDouble("Credits needed", p.getRequiredCredits()));
            if (manager.update(p)) std::cout << "Programme updated.\n";
        }
        else if (choice == 4) {
            listProgrammes();
            int id = readInt("ID to delete: ");
            if (confirm("Delete programme " + std::to_string(id) + "?")) {
                if (manager.remove(id)) std::cout << "Programme deleted.\n";
                else std::cout << "Nothing was deleted.\n";
            }
        }
    }
}

// List, add, edit and delete semesters
static void manageSemesters() {
    SemesterManager manager;
    while (true) {
        int choice = crudChoice("Semesters");
        if (choice == 0) return;
        if (choice == 1) {
            listSemesters();
        }
        else if (choice == 2) {
            Semester s;
            s.setSemesterName(readRequired("Name (e.g. Fall 2026): "));
            s.setAcademicYear(readRequired("Academic year (e.g. 2026/2027): "));
            s.setStartDate(readRequired("Start date (YYYY-MM-DD): "));
            s.setEndDate(readRequired("End date (YYYY-MM-DD): "));
            if (manager.create(s)) std::cout << "Semester added.\n";
        }
        else if (choice == 3) {
            listSemesters();
            Semester s;
            if (!manager.readById(readInt("ID to edit: "), s)) { std::cout << "Not found.\n"; continue; }
            std::cout << "(Press Enter to keep the value in brackets)\n";
            s.setSemesterName(editText("Name", s.getSemesterName()));
            s.setAcademicYear(editText("Academic year", s.getAcademicYear()));
            s.setStartDate(editText("Start date", s.getStartDate()));
            s.setEndDate(editText("End date", s.getEndDate()));
            if (manager.update(s)) std::cout << "Semester updated.\n";
        }
        else if (choice == 4) {
            listSemesters();
            int id = readInt("ID to delete: ");
            if (confirm("Delete semester " + std::to_string(id) + "?")) {
                if (manager.remove(id)) std::cout << "Semester deleted.\n";
                else std::cout << "Nothing was deleted.\n";
            }
        }
    }
}

// List, add, edit and delete courses
static void manageCourses() {
    CourseManager manager;
    while (true) {
        int choice = crudChoice("Courses");
        if (choice == 0) return;
        if (choice == 1) {
            listCourses(manager.readAll());
        }
        else if (choice == 2) {
            Course c;
            c.setCourseCode(readRequired("Course code (e.g. CS313): "));
            c.setCourseTitle(readRequired("Title: "));
            c.setCredits(readDouble("Credits: "));
            listDepartments();
            c.setDepartmentId(readInt("Department ID: "));
            c.setLecturerId(readInt("Lecturer person ID (0 = none yet): "));
            if (manager.create(c)) std::cout << "Course added.\n";
        }
        else if (choice == 3) {
            listCourses(manager.readAll());
            Course c;
            if (!manager.readById(readInt("ID to edit: "), c)) { std::cout << "Not found.\n"; continue; }
            std::cout << "(Press Enter to keep the value in brackets; lecturer 0 = none)\n";
            c.setCourseCode(editText("Course code", c.getCourseCode()));
            c.setCourseTitle(editText("Title", c.getCourseTitle()));
            c.setCredits(editDouble("Credits", c.getCredits()));
            c.setDepartmentId(editInt("Department ID", c.getDepartmentId()));
            c.setLecturerId(editInt("Lecturer person ID", c.getLecturerId()));
            if (manager.update(c)) std::cout << "Course updated.\n";
        }
        else if (choice == 4) {
            listCourses(manager.readAll());
            int id = readInt("ID to delete: ");
            if (confirm("Delete course " + std::to_string(id) + "?")) {
                if (manager.remove(id)) std::cout << "Course deleted.\n";
                else std::cout << "Nothing was deleted.\n";
            }
        }
    }
}

// ================= Registration (shared by admin and students) =================

// Lets someone pick a semester and a course, then registers the student
static void registerForCourse(int studentId) {
    SemesterManager semesters;
    CourseManager courses;
    EnrollmentManager enrollments;

    listSemesters();
    Semester s;
    if (!semesters.readById(readInt("Semester ID: "), s)) { std::cout << "No such semester.\n"; return; }

    listCourses(courses.readAll());
    Course c;
    if (!courses.readById(readInt("Course ID: "), c)) { std::cout << "No such course.\n"; return; }

    if (enrollments.create(Enrollment(0, studentId, c.getCourseId(), s.getSemesterId(), "")))
        std::cout << "Registered for " << c.getCourseCode() << " in " << s.getSemesterName() << ".\n";
}

// Shows the class list for one course in one semester
static void showClassList(int courseId) {
    EnrollmentManager enrollments;
    SemesterManager semesters;
    listSemesters();
    Semester s;
    if (!semesters.readById(readInt("Semester ID: "), s)) { std::cout << "No such semester.\n"; return; }
    std::cout << "\nClass list for " << courseText(courseId) << ", " << s.getSemesterName() << ":";
    listEnrollments(enrollments.readByCourse(courseId, s.getSemesterId()));
}

// Admin: register students, move or drop registrations, see class lists
static void manageRegistrations() {
    EnrollmentManager manager;
    CourseManager courses;
    while (true) {
        std::cout << "\n--- Course registration ---\n"
            << "1. List all registrations\n2. Register a student\n3. Move a registration (edit)\n"
            << "4. Drop a registration\n5. Class list for a course\n0. Back\n";
        int choice = readInt("Choose: ");
        if (choice == 0) return;
        if (choice == 1) {
            listEnrollments(manager.readAll());
        }
        else if (choice == 2) {
            registerForCourse(readInt("Student person ID: "));
        }
        else if (choice == 3) {
            listEnrollments(manager.readAll());
            Enrollment e;
            if (!manager.readById(readInt("Registration ID to move: "), e)) { std::cout << "Not found.\n"; continue; }
            std::cout << "(Press Enter to keep the value in brackets)\n";
            e.setCourseId(editInt("Course ID", e.getCourseId()));
            e.setSemesterId(editInt("Semester ID", e.getSemesterId()));
            if (manager.update(e)) std::cout << "Registration updated.\n";
        }
        else if (choice == 4) {
            listEnrollments(manager.readAll());
            int id = readInt("Registration ID to drop: ");
            if (confirm("Drop registration " + std::to_string(id) + "?")) {
                if (manager.remove(id)) std::cout << "Registration dropped.\n";
                else std::cout << "Nothing was dropped.\n";
            }
        }
        else if (choice == 5) {
            listCourses(courses.readAll());
            showClassList(readInt("Course ID: "));
        }
    }
}

// ================= Menus for each role =================

// Admin: everything
static void adminMenu() {
    while (true) {
        std::cout << "\n=== Academics (Admin) ===\n"
            << "1. Departments\n2. Programmes\n3. Semesters\n4. Courses\n5. Course registration\n0. Back\n";
        int choice = readInt("Choose: ");
        if (choice == 0) return;
        if (choice == 1) manageDepartments();
        else if (choice == 2) manageProgrammes();
        else if (choice == 3) manageSemesters();
        else if (choice == 4) manageCourses();
        else if (choice == 5) manageRegistrations();
    }
}

// Faculty: only their own courses and class lists
static void facultyMenu(int facultyId) {
    CourseManager courses;
    while (true) {
        std::cout << "\n=== Academics (Faculty) ===\n"
            << "1. View my courses\n2. View class list for one of my courses\n0. Back\n";
        int choice = readInt("Choose: ");
        if (choice == 0) return;
        if (choice == 1) {
            listCourses(courses.readByLecturer(facultyId));
        }
        else if (choice == 2) {
            listCourses(courses.readByLecturer(facultyId));
            Course c;
            if (!courses.readById(readInt("Course ID: "), c) || c.getLecturerId() != facultyId) {
                std::cout << "You can only view class lists for your own courses.\n";
                continue;
            }
            showClassList(c.getCourseId());
        }
    }
}

// Student: register, view and drop their own courses only
static void studentMenu(int studentId) {
    EnrollmentManager enrollments;
    while (true) {
        std::cout << "\n=== Academics (Student) ===\n"
            << "1. Register for a course\n2. View my registered courses\n3. Drop a course\n0. Back\n";
        int choice = readInt("Choose: ");
        if (choice == 0) return;
        if (choice == 1) {
            registerForCourse(studentId);
        }
        else if (choice == 2) {
            listEnrollments(enrollments.readByStudent(studentId));
        }
        else if (choice == 3) {
            listEnrollments(enrollments.readByStudent(studentId));
            Enrollment e;
            int id = readInt("Registration ID to drop: ");
            if (!enrollments.readById(id, e) || e.getStudentId() != studentId) {
                std::cout << "That isn't one of your registrations.\n";
                continue;
            }
            if (confirm("Drop " + courseText(e.getCourseId()) + "?")) {
                if (enrollments.remove(id)) std::cout << "Course dropped.\n";
            }
        }
    }
}

void academicsMenu(const User& user) {
    if (user.getRole() == "Admin") adminMenu();
    else if (user.getRole() == "Faculty") facultyMenu(user.getPersonId());
    else if (user.getRole() == "Student") studentMenu(user.getPersonId());
    else std::cout << "Your account has no access to academics.\n";
}