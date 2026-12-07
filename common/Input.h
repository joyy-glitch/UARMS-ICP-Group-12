#pragma once
#include <string>
#include <vector>


class Input {
public:
    static std::string readText(const std::string& prompt, bool required = true, const std::string& current = "");

    static int readInt(const std::string& prompt, int min, int max);
    
    static int readIntKeep(const std::string& prompt, int min, int max, int current);

    static std::string readDate(const std::string& prompt, const std::string& current = "");

    static std::string readEmail(const std::string& prompt, const std::string& current = "");

    static std::string readPhone(const std::string& prompt, bool required = true, const std::string& current = "");

    static std::string readChoice(const std::string& prompt, const std::vector<std::string>& options,
                                  const std::string& current = "");

    static bool readYesNo(const std::string& prompt);

    static std::string readPassword(const std::string& prompt);

    static void pause();

    static bool isValidDate(const std::string& text);

private:
    
    static std::string trim(const std::string& text);
};
