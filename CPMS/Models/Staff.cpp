#include "Staff.h"

Staff::Staff(const std::string& userId, const std::string& name,
             const std::string& email, const std::string& phoneNumber,
             const std::string& passwordHash, const std::string& universityId,
             const std::string& department, const std::string& position)
    : UniversityMember(userId, name, email, phoneNumber, passwordHash, universityId, department),
      position(position) {}

std::string Staff::getPosition() const { return position; }
void Staff::setPosition(const std::string& value) { position = value; }
std::string Staff::getStaffInfo() const
{
    return getName() + " | ID: " + getUniversityId() + " | Position: " + position;
}
std::string Staff::getRole() const { return "Staff"; }
