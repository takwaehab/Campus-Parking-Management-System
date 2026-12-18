#include "Administrator.h"

Administrator::Administrator(const std::string& userId, const std::string& name,
                             const std::string& email, const std::string& phoneNumber,
                             const std::string& passwordHash, const std::string& adminLevel)
    : User(userId, name, email, phoneNumber, passwordHash), adminLevel(adminLevel) {}

std::string Administrator::getAdminLevel() const { return adminLevel; }
void Administrator::setAdminLevel(const std::string& value) { adminLevel = value; }
std::string Administrator::getRole() const { return "Administrator"; }
