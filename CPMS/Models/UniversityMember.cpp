#include "UniversityMember.h"

UniversityMember::UniversityMember(const std::string& userId, const std::string& name,
                                   const std::string& email, const std::string& phoneNumber,
                                   const std::string& passwordHash,
                                   const std::string& universityId, const std::string& department)
    : User(userId, name, email, phoneNumber, passwordHash),
      universityId(universityId), department(department) {}

std::string UniversityMember::getUniversityId() const { return universityId; }
std::string UniversityMember::getDepartment() const { return department; }
void UniversityMember::setUniversityId(const std::string& value) { universityId = value; }
void UniversityMember::setDepartment(const std::string& value) { department = value; }
std::string UniversityMember::getRole() const { return "UniversityMember"; }
