#ifndef UNIVERSITY_MEMBER_H
#define UNIVERSITY_MEMBER_H

#include "User.h"
#include <string>

class UniversityMember : public User
{
protected:
    std::string universityId;
    std::string department;

public:
    UniversityMember(const std::string& userId, const std::string& name,
                    const std::string& email, const std::string& phoneNumber,
                    const std::string& passwordHash,
                    const std::string& universityId, const std::string& department);

    std::string getUniversityId() const;
    std::string getDepartment() const;
    void setUniversityId(const std::string& universityId);
    void setDepartment(const std::string& department);
    std::string getRole() const override;
};

#endif
