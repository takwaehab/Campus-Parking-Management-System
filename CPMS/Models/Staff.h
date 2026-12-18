#ifndef STAFF_H
#define STAFF_H

#include "UniversityMember.h"
#include <string>

class Staff : public UniversityMember
{
private:
    std::string position;

public:
    Staff(const std::string& userId, const std::string& name,
          const std::string& email, const std::string& phoneNumber,
          const std::string& passwordHash, const std::string& universityId,
          const std::string& department, const std::string& position);

    std::string getPosition() const;
    void setPosition(const std::string& position);
    std::string getStaffInfo() const;
    std::string getRole() const override;
};

#endif
