#include "SecurityOfficer.h"

SecurityOfficer::SecurityOfficer(const std::string& userId, const std::string& name,
                                 const std::string& email, const std::string& phoneNumber,
                                 const std::string& passwordHash, const std::string& badgeNumber)
    : User(userId, name, email, phoneNumber, passwordHash), badgeNumber(badgeNumber) {}

std::string SecurityOfficer::getBadgeNumber() const { return badgeNumber; }
void SecurityOfficer::setBadgeNumber(const std::string& value) { badgeNumber = value; }
std::string SecurityOfficer::getRole() const { return "SecurityOfficer"; }
