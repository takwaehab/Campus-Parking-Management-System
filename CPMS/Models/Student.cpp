#include "Student.h"
#include <sstream>

Student::Student(const std::string& userId, const std::string& name,
                 const std::string& email, const std::string& phoneNumber,
                 const std::string& passwordHash, const std::string& universityId,
                 const std::string& department, const std::string& major, int level)
    : UniversityMember(userId, name, email, phoneNumber, passwordHash, universityId, department),
      major(major), level(level) {}

std::string Student::getMajor() const { return major; }
int Student::getLevel() const { return level; }
void Student::setMajor(const std::string& value) { major = value; }
void Student::setLevel(int value) { level = value; }
std::string Student::getStudentInfo() const
{
    std::ostringstream info;
    info << getName() << " | ID: " << getUniversityId()
         << " | Major: " << major << " | Level: " << level;
    return info.str();
}
std::string Student::getRole() const { return "Student"; }
