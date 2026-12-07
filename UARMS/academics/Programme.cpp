#include "academics/Programme.h"

Programme::Programme()
    : programmeId(0), departmentId(0), durationYears(4), requiredCredits(0.0) {
}

Programme::Programme(int programmeId, int departmentId, const std::string& programmeName,
    const std::string& degreeType, int durationYears, double requiredCredits)
    : programmeId(programmeId), departmentId(departmentId), programmeName(programmeName),
    degreeType(degreeType), durationYears(durationYears), requiredCredits(requiredCredits) {
}

int Programme::getProgrammeId() const { return programmeId; }
int Programme::getDepartmentId() const { return departmentId; }
std::string Programme::getProgrammeName() const { return programmeName; }
std::string Programme::getDegreeType() const { return degreeType; }
int Programme::getDurationYears() const { return durationYears; }
double Programme::getRequiredCredits() const { return requiredCredits; }

void Programme::setProgrammeId(int programmeId) { this->programmeId = programmeId; }
void Programme::setDepartmentId(int departmentId) { this->departmentId = departmentId; }
void Programme::setProgrammeName(const std::string& programmeName) { this->programmeName = programmeName; }
void Programme::setDegreeType(const std::string& degreeType) { this->degreeType = degreeType; }
void Programme::setDurationYears(int durationYears) { this->durationYears = durationYears; }
void Programme::setRequiredCredits(double requiredCredits) { this->requiredCredits = requiredCredits; }