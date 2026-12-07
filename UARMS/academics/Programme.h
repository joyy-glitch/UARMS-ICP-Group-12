#pragma once
#include <string>

// A degree programme, e.g. BSc Computer Science (a row in programmes)
class Programme {
public:
    // Creates an empty programme
    Programme();
    // Creates a programme with all its values filled in
    Programme(int programmeId, int departmentId, const std::string& programmeName,
        const std::string& degreeType, int durationYears, double requiredCredits);

    // Returns the programme ID
    int getProgrammeId() const;
    // Returns the ID of the department that runs it
    int getDepartmentId() const;
    // Returns the programme name
    std::string getProgrammeName() const;
    // Returns the degree type, e.g. BSc
    std::string getDegreeType() const;
    // Returns how many years it takes
    int getDurationYears() const;
    // Returns the credits needed to graduate
    double getRequiredCredits() const;

    // Sets the programme ID
    void setProgrammeId(int programmeId);
    // Sets the department ID
    void setDepartmentId(int departmentId);
    // Sets the programme name
    void setProgrammeName(const std::string& programmeName);
    // Sets the degree type
    void setDegreeType(const std::string& degreeType);
    // Sets the duration in years
    void setDurationYears(int durationYears);
    // Sets the credits needed to graduate
    void setRequiredCredits(double requiredCredits);

private:
    int programmeId;
    int departmentId;
    std::string programmeName;
    std::string degreeType;
    int durationYears;
    double requiredCredits;
};