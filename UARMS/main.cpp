#include <iostream>
#include <string>
#include "common/User.h"
#include "common/Login.h"
#include "people/PeopleMenu.h"
#include "academics/AcademicsMenu.h"

// Member 3's menu (declared here until their records/ folder is merged)
void recordsMenu(const User& user);

// Reads a menu choice as a number (-1 if it isn't one)
static int readChoice() {
    std::string text;
    std::getline(std::cin, text);
    try { return std::stoi(text); }
    catch (...) { return -1; }
}

// Starts UARMS: log in, then show the main menu for that user
int main() {
    std::cout << "=== UARMS - University Academic Record Management System ===\n";
    while (true) {
        std::cout << "\n1. Log in\n0. Exit\nChoose: ";
        int start = readChoice();
        if (start == 0) break;
        if (start != 1) continue;

        User user;
        if (!loginScreen(user)) return 0;   // 3 wrong tries closes the program

        bool loggedIn = true;
        while (loggedIn) {
            std::cout << "\n=== Main menu ===\n"
                << "1. People\n2. Academics\n3. Records (grades, fees, reports)\n9. Log out\n0. Exit\nChoose: ";
            switch (readChoice()) {
            case 1: peopleMenu(user); break;
            case 2: academicsMenu(user); break;
            case 3: recordsMenu(user); break;
            case 9: loggedIn = false; break;
            case 0: std::cout << "Goodbye.\n"; return 0;
            default: std::cout << "Please choose from the menu.\n";
            }
        }
    }
    std::cout << "Goodbye.\n";
    return 0;
}