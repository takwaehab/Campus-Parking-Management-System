#ifndef STUDENT_H
#define STUDENT_H

#include "UniversityMember.h"
#include <string>

class Student : public UniversityMember
{
private:
    std::string major;
    int level;

public:
    Student(const std::string& userId, const std::string& name,
            const std::string& email, const std::string& phoneNumber,
            const std::string& passwordHash, const std::string& universityId,
            const std::string& department, const std::string& major, int level);

    std::string getMajor() const;
    int getLevel() const;
    void setMajor(const std::string& major);
    void setLevel(int level);
    std::string getStudentInfo() const;
    std::string getRole() const override;
};

#endif
