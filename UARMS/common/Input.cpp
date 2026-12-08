#include "common/Input.h"
#include <cctype>
#include <cstdlib>
#include <iostream>

std::string Input::trim(const std::string& text)
{
    size_t start = text.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

std::string Input::readText(const std::string& prompt, bool required, const std::string& current)
{
    while (true) {
        std::cout << prompt;
        if (!current.empty()) {
            std::cout << " [" << current << "]";
        }
        std::cout << ": ";

        std::string line;
        if (!std::getline(std::cin, line)) {
            if (std::cin.eof()) {        // keyboard closed (Ctrl+Z) - stop instead of looping forever
                std::cout << "\nInput closed. Exiting.\n";
                std::exit(0);
            }
            std::cin.clear();
            continue;
        }
        line = trim(line);

        if (line.empty()) {
            if (!current.empty()) {
                return current;          // Enter keeps the old value
            }
            if (!required) {
                return "";
            }
            std::cout << "  This field is required.\n";
            continue;
        }
        if (line == "-" && !required) {
            return "";                   // "-" clears an optional field
        }
        return line;
    }
}

int Input::readInt(const std::string& prompt, int min, int max)
{
    while (true) {
        std::string line = readText(prompt);
        try {
            size_t used = 0;
            int value = std::stoi(line, &used);
            if (used == line.size() && value >= min && value <= max) {
                return value;
            }
        }
        catch (...) {
            // not a number - fall through to the message
        }
        std::cout << "  Enter a whole number from " << min << " to " << max << ".\n";
    }
}

int Input::readIntKeep(const std::string& prompt, int min, int max, int current)
{
    while (true) {
        std::string line = readText(prompt, true, std::to_string(current));
        try {
            size_t used = 0;
            int value = std::stoi(line, &used);
            if (used == line.size() && value >= min && value <= max) {
                return value;
            }
        }
        catch (...) {
        }
        std::cout << "  Enter a whole number from " << min << " to " << max << ".\n";
    }
}

bool Input::isValidDate(const std::string& text)
{
    if (text.size() != 10 || text[4] != '-' || text[7] != '-') {
        return false;
    }
    for (int i : {0, 1, 2, 3, 5, 6, 8, 9}) {
        if (!std::isdigit(static_cast<unsigned char>(text[i]))) {
            return false;
        }
    }
    int year = std::stoi(text.substr(0, 4));
    int month = std::stoi(text.substr(5, 2));
    int day = std::stoi(text.substr(8, 2));
    if (year < 1900 || year > 2100 || month < 1 || month > 12 || day < 1) {
        return false;
    }
    const int daysInMonth[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int maxDay = daysInMonth[month - 1];
    bool leapYear = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    if (month == 2 && leapYear) {
        maxDay = 29;
    }
    return day <= maxDay;
}

std::string Input::readDate(const std::string& prompt, const std::string& current)
{
    while (true) {
        std::string value = readText(prompt + " (YYYY-MM-DD)", true, current);
        if (isValidDate(value)) {
            return value;
        }
        std::cout << "  Enter a real date like 2005-03-21.\n";
    }
}

std::string Input::readEmail(const std::string& prompt, const std::string& current)
{
    while (true) {
        std::string value = readText(prompt, true, current);
        size_t at = value.find('@');
        bool ok = at != std::string::npos && at > 0
               && value.find('.', at) != std::string::npos
               && value.back() != '.'
               && value.find(' ') == std::string::npos;
        if (ok) {
            return value;
        }
        std::cout << "  Enter a valid email like name@ashesi.edu.gh.\n";
    }
}

std::string Input::readPhone(const std::string& prompt, bool required, const std::string& current)
{
    while (true) {
        std::string value = readText(prompt, required, current);
        if (value.empty() && !required) {
            return value;
        }
        bool ok = value.size() >= 7 && value.size() <= 20;
        for (size_t i = 0; i < value.size() && ok; i++) {
            char c = value[i];
            ok = std::isdigit(static_cast<unsigned char>(c)) || c == ' ' || (c == '+' && i == 0);
        }
        if (ok) {
            return value;
        }
        std::cout << "  Enter a phone number like 0241234567 or +233241234567.\n";
    }
}

std::string Input::readChoice(const std::string& prompt, const std::vector<std::string>& options,
                              const std::string& current)
{
    std::cout << prompt << ":\n";
    int currentNumber = 0;
    for (size_t i = 0; i < options.size(); i++) {
        std::cout << "    " << (i + 1) << ". " << options[i] << "\n";
        if (options[i] == current) {
            currentNumber = static_cast<int>(i) + 1;
        }
    }
    int number = currentNumber > 0
        ? readIntKeep("  Choose", 1, static_cast<int>(options.size()), currentNumber)
        : readInt("  Choose", 1, static_cast<int>(options.size()));
    return options[number - 1];
}

bool Input::readYesNo(const std::string& prompt)
{
    while (true) {
        std::string value = readText(prompt + " (y/n)");
        char c = static_cast<char>(std::tolower(static_cast<unsigned char>(value[0])));
        if (value.size() == 1 && (c == 'y' || c == 'n')) {
            return c == 'y';
        }
        std::cout << "  Type y or n.\n";
    }
}

std::string Input::readPassword(const std::string& prompt)
{
    std::cout << prompt << ": ";
    std::string password;
    std::getline(std::cin, password);
    return password;
}

void Input::pause()
{
    std::cout << "\nPress Enter to continue...";
    std::string ignored;
    std::getline(std::cin, ignored);
}
