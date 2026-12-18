#ifndef ADMINISTRATOR_H
#define ADMINISTRATOR_H

#include "User.h"
#include <string>

class Administrator : public User
{
private:
    std::string adminLevel;

public:
    Administrator(const std::string& userId, const std::string& name,
                  const std::string& email, const std::string& phoneNumber,
                  const std::string& passwordHash, const std::string& adminLevel);
    std::string getAdminLevel() const;
    void setAdminLevel(const std::string& adminLevel);
    std::string getRole() const override;
};

#endif
