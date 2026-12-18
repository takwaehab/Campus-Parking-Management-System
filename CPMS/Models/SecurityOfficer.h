#ifndef SECURITY_OFFICER_H
#define SECURITY_OFFICER_H

#include "User.h"
#include <string>

class SecurityOfficer : public User
{
private:
    std::string badgeNumber;

public:
    SecurityOfficer(const std::string& userId, const std::string& name,
                    const std::string& email, const std::string& phoneNumber,
                    const std::string& passwordHash, const std::string& badgeNumber);
    std::string getBadgeNumber() const;
    void setBadgeNumber(const std::string& badgeNumber);
    std::string getRole() const override;
};

#endif
