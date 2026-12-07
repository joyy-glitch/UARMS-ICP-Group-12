#include "people/PeopleMenu.h"
#include "common/DBConnection.h"
#include "common/Input.h"
#include "common/PersonManager.h"
#include "common/UserManager.h"
#include "people/AdminStaffManager.h"
#include "people/FacultyManager.h"
#include "people/StudentManager.h"

#include <algorithm>
#include <cctype>
#include <climits>
#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>


namespace {

const int PAGE_SIZE = 20;            // rows shown before asking to see more
const int MIN_PASSWORD_LENGTH = 6;

//Small helpers
// Prints a section title.
void printTitle(const std::string& title)
{
    std::cout << "\n---------- " << title << " ----------\n";
}

// Cuts text to fit a table column.
std::string fit(const std::string& text, size_t width)
{
    if (text.size() <= width) {
        return text;
    }
    return text.substr(0, width - 3) + "...";
}

// After every PAGE_SIZE rows, asks whether to show more. Returns false to stop.
bool keepPaging(size_t shown, size_t total)
{
    if (shown % PAGE_SIZE != 0 || shown >= total) {
        return true;
    }
    std::cout << "  -- " << shown << " of " << total << " shown. Press Enter for more, or type q to stop: ";
    std::string answer;
    std::getline(std::cin, answer);
    return answer != "q" && answer != "Q";
}


// Lists programmes. Returns false if there are none yet.
bool showProgrammes()
{
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::Statement> stmt(con->createStatement());
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery(
            "SELECT programme_id, degree_type, programme_name FROM programmes ORDER BY programme_name"));
        std::cout << "  Programmes:\n";
        int count = 0;
        while (rs->next()) {
            std::cout << "    " << std::setw(4) << rs->getInt("programme_id") << "  "
                      << rs->getString("degree_type") << " " << rs->getString("programme_name") << "\n";
            count++;
        }
        if (count == 0) {
            std::cout << "    (none yet - programmes must be added before students)\n";
        }
        return count > 0;
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "list the programmes");
        return false;
    }
}

// Lists departments. Returns false if there are none yet.
bool showDepartments()
{
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::Statement> stmt(con->createStatement());
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery(
            "SELECT department_id, department_code, department_name FROM departments ORDER BY department_name"));
        std::cout << "  Departments:\n";
        int count = 0;
        while (rs->next()) {
            std::cout << "    " << std::setw(4) << rs->getInt("department_id") << "  "
                      << rs->getString("department_code") << " - " << rs->getString("department_name") << "\n";
            count++;
        }
        if (count == 0) {
            std::cout << "    (none yet - departments must be added before faculty)\n";
        }
        return count > 0;
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "list the departments");
        return false;
    }
}

// Returns true if a row with this ID exists. sql must be "SELECT 1 FROM ... WHERE ..._id = ?".
bool idExists(const std::string& sql, int id)
{
    try {
        sql::Connection* con = DBConnection::get();
        std::unique_ptr<sql::PreparedStatement> stmt(con->prepareStatement(sql));
        stmt->setInt(1, id);
        std::unique_ptr<sql::ResultSet> rs(stmt->executeQuery());
        return rs->next();
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "check the ID");
        return false;
    }
}

// Asks for a programme ID until it matches a real programme. current = 0 means no current value.
int readProgrammeId(int current)
{
    while (true) {
        int id = current > 0 ? Input::readIntKeep("Programme ID", 1, INT_MAX, current)
                             : Input::readInt("Programme ID", 1, INT_MAX);
        if (idExists("SELECT 1 FROM programmes WHERE programme_id = ?", id)) {
            return id;
        }
        std::cout << "  No programme has that ID. Pick one from the list above.\n";
    }
}

// Asks for a department ID until it matches a real department. current = 0 means no current value.
int readDepartmentId(int current)
{
    while (true) {
        int id = current > 0 ? Input::readIntKeep("Department ID", 1, INT_MAX, current)
                             : Input::readInt("Department ID", 1, INT_MAX);
        if (idExists("SELECT 1 FROM departments WHERE department_id = ?", id)) {
            return id;
        }
        std::cout << "  No department has that ID. Pick one from the list above.\n";
    }
}

//Forms
// Asks for the personal details shared by everyone (works on any Person - polymorphism).
void fillPersonForm(Person& person)
{
    std::cout << "\n  Personal details\n";
    person.setFirstName(Input::readText("First name", true, person.getFirstName()));
    person.setLastName(Input::readText("Last name (surname)", true, person.getLastName()));
    person.setOtherNames(Input::readText("Other names (optional)", false, person.getOtherNames()));
    person.setGender(Input::readChoice("Gender", { "Male", "Female" }, person.getGender()));
    person.setDateOfBirth(Input::readDate("Date of birth", person.getDateOfBirth()));
    person.setNationality(Input::readText("Nationality", true,
        person.getNationality().empty() ? "Ghanaian" : person.getNationality()));
    std::cout << "\n  Contact details\n";
    person.setPhone(Input::readPhone("Phone", true, person.getPhone()));
    person.setEmail(Input::readEmail("Email", person.getEmail()));
    person.setAddress(Input::readText("Residential address (optional)", false, person.getAddress()));
}

// Asks for the student admission form details. Returns false if there are no programmes to choose.
bool fillStudentForm(Student& student, bool editing)
{
    fillPersonForm(student);

    std::cout << "\n  Admission details\n";
    if (!showProgrammes()) {
        return false;
    }
    student.setProgrammeId(readProgrammeId(student.getProgrammeId()));
    student.setAdmissionYear(student.getAdmissionYear() > 0
        ? Input::readIntKeep("Admission year", 1990, 2100, student.getAdmissionYear())
        : Input::readInt("Admission year", 1990, 2100));
    student.setPreviousSchool(Input::readText("Previous school (optional)", false, student.getPreviousSchool()));
    student.setGuardianName(Input::readText("Parent/guardian name (optional)", false, student.getGuardianName()));
    student.setGuardianPhone(Input::readPhone("Parent/guardian phone (optional)", false, student.getGuardianPhone()));
    if (editing) {
        student.setStatus(Input::readChoice("Status",
            { "Active", "Graduated", "Withdrawn", "Suspended" }, student.getStatus()));
    }
    return true;
}

// Asks for the academic staff application form details. Returns false if there are no departments.
bool fillFacultyForm(Faculty& faculty)
{
    fillPersonForm(faculty);

    std::cout << "\n  Employment details\n";
    if (!showDepartments()) {
        return false;
    }
    faculty.setDepartmentId(readDepartmentId(faculty.getDepartmentId()));
    faculty.setAcademicRank(Input::readText("Academic rank (e.g. Lecturer)", true, faculty.getAcademicRank()));
    faculty.setHighestQualification(Input::readText("Highest qualification (e.g. PhD Computer Science)",
        true, faculty.getHighestQualification()));
    faculty.setSpecialization(Input::readText("Specialization (optional)", false, faculty.getSpecialization()));
    faculty.setHireDate(Input::readDate("Hire date", faculty.getHireDate()));
    return true;
}

// Asks for the admin staff details.
void fillAdminStaffForm(AdminStaff& staff)
{
    fillPersonForm(staff);

    std::cout << "\n  Job details\n";
    staff.setJobTitle(Input::readText("Job title (e.g. Registrar)", true, staff.getJobTitle()));
    staff.setOffice(Input::readText("Office (optional)", false, staff.getOffice()));
    staff.setHireDate(Input::readDate("Hire date", staff.getHireDate()));
}

// Login accounts
// Asks for a new password twice until both match and it is long enough.
std::string readNewPassword()
{
    while (true) {
        std::string first = Input::readPassword("New password (at least 6 characters)");
        if (static_cast<int>(first.size()) < MIN_PASSWORD_LENGTH) {
            std::cout << "  Too short.\n";
            continue;
        }
        std::string second = Input::readPassword("Type it again");
        if (first == second) {
            return first;
        }
        std::cout << "  The two passwords don't match. Try again.\n";
    }
}

// Asks for a username with no spaces. suggestion is offered as the default.
std::string readUsername(const std::string& suggestion)
{
    while (true) {
        std::string name = Input::readText("Username", true, suggestion);
        if (name.find(' ') == std::string::npos && name.size() <= 50) {
            return name;
        }
        std::cout << "  Usernames can't contain spaces.\n";
    }
}

// Makes a username suggestion like "ama.mensah".
std::string suggestUsername(const Person& person)
{
    std::string name = person.getFirstName() + "." + person.getLastName();
    name.erase(std::remove(name.begin(), name.end(), ' '), name.end());
    std::transform(name.begin(), name.end(), name.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return name;
}

// Creates a login for a person. The role always comes from the person's type, never typed in.
void createLoginFor(const Person& person)
{
    User existing;
    UserManager users;
    if (users.readByPersonId(person.getPersonId(), existing)) {
        std::cout << "  " << person.getFullName() << " already has a login: " << existing.getUsername() << "\n";
        return;
    }

    User account;
    account.setPersonId(person.getPersonId());
    account.setRole(person.getRole());          // virtual call: Student / Faculty / Admin
    account.setUsername(readUsername(suggestUsername(person)));
    account.setPassword(readNewPassword());

    if (users.create(account)) {
        std::cout << "  Login created for " << person.getFullName() << " (" << account.getRole() << ").\n";
    }
}

// Loads anyone by person ID as the right child class (Student, Faculty or AdminStaff).
// Returns nullptr if the ID isn't found.
std::unique_ptr<Person> loadPerson(int personId)
{
    std::string role = PersonManager::findRole(personId);
    if (role == "Student") {
        auto student = std::make_unique<Student>();
        if (StudentManager().readById(personId, *student)) {
            return student;
        }
    }
    else if (role == "Faculty") {
        auto faculty = std::make_unique<Faculty>();
        if (FacultyManager().readById(personId, *faculty)) {
            return faculty;
        }
    }
    else if (role == "Admin") {
        auto staff = std::make_unique<AdminStaff>();
        if (AdminStaffManager().readById(personId, *staff)) {
            return staff;
        }
    }
    return nullptr;
}


// Tables
// Prints students as a table, PAGE_SIZE rows at a time.
void printStudents(const std::vector<Student>& students)
{
    if (students.empty()) {
        std::cout << "  No students found.\n";
        return;
    }
    std::cout << std::left
              << "  " << std::setw(7) << "ID" << std::setw(28) << "Name" << std::setw(30) << "Programme"
              << std::setw(6) << "Year" << "Status\n"
              << "  " << std::string(78, '-') << "\n";
    for (size_t i = 0; i < students.size(); i++) {
        const Student& s = students[i];
        std::cout << "  " << std::setw(7) << s.getPersonId() << std::setw(28) << fit(s.getFullName(), 27)
                  << std::setw(30) << fit(s.getProgrammeName(), 29) << std::setw(6) << s.getAdmissionYear()
                  << s.getStatus() << "\n";
        if (!keepPaging(i + 1, students.size())) {
            break;
        }
    }
    std::cout << std::right << "  Total: " << students.size() << "\n";
}

// Prints faculty as a table.
void printFaculty(const std::vector<Faculty>& list)
{
    if (list.empty()) {
        std::cout << "  No faculty found.\n";
        return;
    }
    std::cout << std::left
              << "  " << std::setw(7) << "ID" << std::setw(28) << "Name" << std::setw(26) << "Department"
              << "Rank\n"
              << "  " << std::string(78, '-') << "\n";
    for (size_t i = 0; i < list.size(); i++) {
        const Faculty& f = list[i];
        std::cout << "  " << std::setw(7) << f.getPersonId() << std::setw(28) << fit(f.getFullName(), 27)
                  << std::setw(26) << fit(f.getDepartmentName(), 25) << f.getAcademicRank() << "\n";
        if (!keepPaging(i + 1, list.size())) {
            break;
        }
    }
    std::cout << std::right << "  Total: " << list.size() << "\n";
}

// Prints admin staff as a table.
void printAdminStaff(const std::vector<AdminStaff>& list)
{
    if (list.empty()) {
        std::cout << "  No admin staff found.\n";
        return;
    }
    std::cout << std::left
              << "  " << std::setw(7) << "ID" << std::setw(28) << "Name" << std::setw(26) << "Job title"
              << "Office\n"
              << "  " << std::string(78, '-') << "\n";
    for (size_t i = 0; i < list.size(); i++) {
        const AdminStaff& a = list[i];
        std::cout << "  " << std::setw(7) << a.getPersonId() << std::setw(28) << fit(a.getFullName(), 27)
                  << std::setw(26) << fit(a.getJobTitle(), 25) << (a.getOffice().empty() ? "-" : a.getOffice())
                  << "\n";
        if (!keepPaging(i + 1, list.size())) {
            break;
        }
    }
    std::cout << std::right << "  Total: " << list.size() << "\n";
}

// Prints login accounts as a table.
void printUsers(const std::vector<User>& list)
{
    if (list.empty()) {
        std::cout << "  No login accounts found.\n";
        return;
    }
    std::cout << std::left
              << "  " << std::setw(8) << "UserID" << std::setw(22) << "Username" << std::setw(28) << "Name"
              << std::setw(10) << "Role" << "Active\n"
              << "  " << std::string(76, '-') << "\n";
    for (size_t i = 0; i < list.size(); i++) {
        const User& u = list[i];
        std::cout << "  " << std::setw(8) << u.getUserId() << std::setw(22) << fit(u.getUsername(), 21)
                  << std::setw(28) << fit(u.getFullName(), 27) << std::setw(10) << u.getRole()
                  << (u.getIsActive() ? "Yes" : "No") << "\n";
        if (!keepPaging(i + 1, list.size())) {
            break;
        }
    }
    std::cout << std::right << "  Total: " << list.size() << "\n";
}

// Admin: students
// Admin menu for students.
void studentsMenu(const User& me)
{
    StudentManager manager;
    while (true) {
        printTitle("Students");
        std::cout << "  1. Add a student (admission form)\n"
                  << "  2. List all students\n"
                  << "  3. Search students by name\n"
                  << "  4. View a student\n"
                  << "  5. Edit a student\n"
                  << "  6. Delete a student\n"
                  << "  0. Back\n";
        int choice = Input::readInt("Choose", 0, 6);
        if (choice == 0) {
            return;
        }

        if (choice == 1) {
            printTitle("New student");
            Student student;
            if (!fillStudentForm(student, false)) {
                Input::pause();
                continue;
            }
            if (manager.create(student)) {
                student.setPersonId(manager.getLastCreatedId());
                std::cout << "\n  Student saved with ID " << student.getPersonId() << ".\n";
                if (Input::readYesNo("Create a login account for this student now?")) {
                    createLoginFor(student);
                }
            }
        }
        else if (choice == 2) {
            printStudents(manager.readAll());
        }
        else if (choice == 3) {
            printStudents(manager.searchByName(Input::readText("Name or part of a name")));
        }
        else if (choice == 4) {
            Student student;
            if (manager.readById(Input::readInt("Student ID", 1, INT_MAX), student)) {
                std::cout << "\n";
                student.displayInfo();
            }
            else {
                std::cout << "  No student has that ID.\n";
            }
        }
        else if (choice == 5) {
            Student student;
            if (!manager.readById(Input::readInt("Student ID", 1, INT_MAX), student)) {
                std::cout << "  No student has that ID.\n";
            }
            else {
                std::cout << "  Press Enter to keep a value. For optional fields, type - to clear.\n";
                if (fillStudentForm(student, true) && manager.update(student)) {
                    std::cout << "  Student updated.\n";
                }
            }
        }
        else if (choice == 6) {
            Student student;
            int id = Input::readInt("Student ID", 1, INT_MAX);
            if (!manager.readById(id, student)) {
                std::cout << "  No student has that ID.\n";
            }
            else if (id == me.getPersonId()) {
                std::cout << "  You can't delete your own record.\n";
            }
            else {
                student.displayInfo();
                if (Input::readYesNo("Delete this student and their login? This can't be undone")
                    && manager.remove(id)) {
                    std::cout << "  Student deleted.\n";
                }
            }
        }
        Input::pause();
    }
}


// Admin: faculty
// Admin menu for faculty.
void facultyMenu(const User& me)
{
    FacultyManager manager;
    while (true) {
        printTitle("Faculty");
        std::cout << "  1. Add a faculty member (staff application form)\n"
                  << "  2. List all faculty\n"
                  << "  3. View a faculty member\n"
                  << "  4. Edit a faculty member\n"
                  << "  5. Delete a faculty member\n"
                  << "  0. Back\n";
        int choice = Input::readInt("Choose", 0, 5);
        if (choice == 0) {
            return;
        }

        if (choice == 1) {
            printTitle("New faculty member");
            Faculty faculty;
            if (!fillFacultyForm(faculty)) {
                Input::pause();
                continue;
            }
            if (manager.create(faculty)) {
                faculty.setPersonId(manager.getLastCreatedId());
                std::cout << "\n  Faculty member saved with ID " << faculty.getPersonId() << ".\n";
                if (Input::readYesNo("Create a login account now?")) {
                    createLoginFor(faculty);
                }
            }
        }
        else if (choice == 2) {
            printFaculty(manager.readAll());
        }
        else if (choice == 3) {
            Faculty faculty;
            if (manager.readById(Input::readInt("Faculty ID", 1, INT_MAX), faculty)) {
                std::cout << "\n";
                faculty.displayInfo();
            }
            else {
                std::cout << "  No faculty member has that ID.\n";
            }
        }
        else if (choice == 4) {
            Faculty faculty;
            if (!manager.readById(Input::readInt("Faculty ID", 1, INT_MAX), faculty)) {
                std::cout << "  No faculty member has that ID.\n";
            }
            else {
                std::cout << "  Press Enter to keep a value. For optional fields, type - to clear.\n";
                if (fillFacultyForm(faculty) && manager.update(faculty)) {
                    std::cout << "  Faculty member updated.\n";
                }
            }
        }
        else if (choice == 5) {
            Faculty faculty;
            int id = Input::readInt("Faculty ID", 1, INT_MAX);
            if (!manager.readById(id, faculty)) {
                std::cout << "  No faculty member has that ID.\n";
            }
            else if (id == me.getPersonId()) {
                std::cout << "  You can't delete your own record.\n";
            }
            else {
                faculty.displayInfo();
                std::cout << "  Their courses will show no lecturer until a new one is assigned.\n";
                if (Input::readYesNo("Delete this faculty member and their login? This can't be undone")
                    && manager.remove(id)) {
                    std::cout << "  Faculty member deleted.\n";
                }
            }
        }
        Input::pause();
    }
}

// Admin: admin staff
// Admin menu for admin staff.
void adminStaffMenu(const User& me)
{
    AdminStaffManager manager;
    while (true) {
        printTitle("Admin staff");
        std::cout << "  1. Add an admin staff member\n"
                  << "  2. List all admin staff\n"
                  << "  3. View an admin staff member\n"
                  << "  4. Edit an admin staff member\n"
                  << "  5. Delete an admin staff member\n"
                  << "  0. Back\n";
        int choice = Input::readInt("Choose", 0, 5);
        if (choice == 0) {
            return;
        }

        if (choice == 1) {
            printTitle("New admin staff member");
            AdminStaff staff;
            fillAdminStaffForm(staff);
            if (manager.create(staff)) {
                staff.setPersonId(manager.getLastCreatedId());
                std::cout << "\n  Admin staff member saved with ID " << staff.getPersonId() << ".\n";
                if (Input::readYesNo("Create a login account now?")) {
                    createLoginFor(staff);
                }
            }
        }
        else if (choice == 2) {
            printAdminStaff(manager.readAll());
        }
        else if (choice == 3) {
            AdminStaff staff;
            if (manager.readById(Input::readInt("Staff ID", 1, INT_MAX), staff)) {
                std::cout << "\n";
                staff.displayInfo();
            }
            else {
                std::cout << "  No admin staff member has that ID.\n";
            }
        }
        else if (choice == 4) {
            AdminStaff staff;
            if (!manager.readById(Input::readInt("Staff ID", 1, INT_MAX), staff)) {
                std::cout << "  No admin staff member has that ID.\n";
            }
            else {
                std::cout << "  Press Enter to keep a value. For optional fields, type - to clear.\n";
                fillAdminStaffForm(staff);
                if (manager.update(staff)) {
                    std::cout << "  Admin staff member updated.\n";
                }
            }
        }
        else if (choice == 5) {
            AdminStaff staff;
            int id = Input::readInt("Staff ID", 1, INT_MAX);
            if (!manager.readById(id, staff)) {
                std::cout << "  No admin staff member has that ID.\n";
            }
            else if (id == me.getPersonId()) {
                std::cout << "  You can't delete your own record.\n";
            }
            else {
                staff.displayInfo();
                if (Input::readYesNo("Delete this staff member and their login? This can't be undone")
                    && manager.remove(id)) {
                    std::cout << "  Admin staff member deleted.\n";
                }
            }
        }
        Input::pause();
    }
}

// Admin: login accounts
// Admin menu for login accounts.
void accountsMenu(const User& me)
{
    UserManager manager;
    while (true) {
        printTitle("Login accounts");
        std::cout << "  1. Create a login for a person\n"
                  << "  2. List all login accounts\n"
                  << "  3. Reset a password\n"
                  << "  4. Enable or disable an account\n"
                  << "  5. Delete a login account\n"
                  << "  0. Back\n";
        int choice = Input::readInt("Choose", 0, 5);
        if (choice == 0) {
            return;
        }

        if (choice == 1) {
            std::unique_ptr<Person> person = loadPerson(Input::readInt("Person ID", 1, INT_MAX));
            if (person) {
                std::cout << "  " << person->getFullName() << " - " << person->getRole() << "\n";
                createLoginFor(*person);
            }
            else {
                std::cout << "  No student, faculty member or admin staff member has that ID.\n";
            }
        }
        else if (choice == 2) {
            printUsers(manager.readAll());
        }
        else if (choice >= 3) {
            User account;
            if (!manager.readById(Input::readInt("User ID (see the list)", 1, INT_MAX), account)) {
                std::cout << "  No login account has that ID.\n";
            }
            else if (choice == 3) {
                std::cout << "  Resetting the password for " << account.getUsername() << ".\n";
                account.setPassword(readNewPassword());
                if (manager.update(account)) {
                    std::cout << "  Password reset. Give the new password to the user privately.\n";
                }
            }
            else if (account.getUserId() == me.getUserId()) {
                std::cout << "  You can't disable or delete your own account.\n";
            }
            else if (choice == 4) {
                account.setIsActive(!account.getIsActive());
                if (manager.update(account)) {
                    std::cout << "  " << account.getUsername() << " is now "
                              << (account.getIsActive() ? "enabled" : "disabled") << ".\n";
                }
            }
            else if (choice == 5) {
                if (Input::readYesNo("Delete the login " + account.getUsername() + "? The person's record stays")
                    && manager.remove(account.getUserId())) {
                    std::cout << "  Login deleted.\n";
                }
            }
        }
        Input::pause();
    }
}

// Everyone: own profile and password
// Shows the logged-in user's own record. displayInfo() runs the right version for their type.
void showMyProfile(const User& me)
{
    std::unique_ptr<Person> person = loadPerson(me.getPersonId());
    if (!person) {
        std::cout << "  Your record could not be found.\n";
        return;
    }
    printTitle("My profile");
    person->displayInfo();
    std::cout << "  Username      : " << me.getUsername() << "\n";
}

// Lets the logged-in user change their own phone, email and address only.
void updateMyContact(const User& me)
{
    std::unique_ptr<Person> person = loadPerson(me.getPersonId());
    if (!person) {
        std::cout << "  Your record could not be found.\n";
        return;
    }
    printTitle("Update my contact details");
    std::cout << "  Press Enter to keep a value.\n";
    person->setPhone(Input::readPhone("Phone", true, person->getPhone()));
    person->setEmail(Input::readEmail("Email", person->getEmail()));
    person->setAddress(Input::readText("Residential address (optional)", false, person->getAddress()));

    try {
        PersonManager::update(DBConnection::get(), *person);
        std::cout << "  Contact details saved.\n";
    }
    catch (sql::SQLException& e) {
        DBConnection::printError(e, "save your contact details");
    }
}

// Lets the logged-in user change their own password (old password needed).
void changeMyPassword(const User& me)
{
    printTitle("Change my password");
    std::string oldPassword = Input::readPassword("Current password");
    std::string newPassword = readNewPassword();
    if (UserManager().changePassword(me.getUserId(), oldPassword, newPassword)) {
        std::cout << "  Password changed.\n";
    }
    else {
        std::cout << "  Current password is wrong. Nothing was changed.\n";
    }
}

// Menu for Faculty and Student users: own record only.
void selfServiceMenu(const User& me)
{
    while (true) {
        printTitle("My account");
        std::cout << "  1. View my profile\n"
                  << "  2. Update my contact details\n"
                  << "  3. Change my password\n"
                  << "  0. Back\n";
        int choice = Input::readInt("Choose", 0, 3);
        if (choice == 0) {
            return;
        }
        if (choice == 1) {
            showMyProfile(me);
        }
        else if (choice == 2) {
            updateMyContact(me);
        }
        else if (choice == 3) {
            changeMyPassword(me);
        }
        Input::pause();
    }
}

// Menu for Admin users: everyone's records and accounts.
void adminPeopleMenu(const User& me)
{
    while (true) {
        printTitle("People and access");
        std::cout << "  1. Students\n"
                  << "  2. Faculty\n"
                  << "  3. Admin staff\n"
                  << "  4. Login accounts\n"
                  << "  5. Look up anyone by ID\n"
                  << "  6. My profile\n"
                  << "  7. Change my password\n"
                  << "  0. Back to main menu\n";
        int choice = Input::readInt("Choose", 0, 7);

        switch (choice) {
        case 0:
            return;
        case 1:
            studentsMenu(me);
            break;
        case 2:
            facultyMenu(me);
            break;
        case 3:
            adminStaffMenu(me);
            break;
        case 4:
            accountsMenu(me);
            break;
        case 5: {
            std::unique_ptr<Person> person = loadPerson(Input::readInt("Person ID", 1, INT_MAX));
            if (person) {
                std::cout << "\n";
                person->displayInfo();   // Student, Faculty or AdminStaff version
            }
            else {
                std::cout << "  No one has that ID.\n";
            }
            Input::pause();
            break;
        }
        case 6:
            showMyProfile(me);
            Input::pause();
            break;
        case 7:
            changeMyPassword(me);
            Input::pause();
            break;
        }
    }
}

}  // namespace

void peopleMenu(const User& user)
{
    if (user.isAdmin()) {
        adminPeopleMenu(user);
    }
    else if (user.isFaculty() || user.isStudent()) {
        selfServiceMenu(user);
    }
    else {
        std::cout << "  You don't have access to this menu.\n";
    }
}
