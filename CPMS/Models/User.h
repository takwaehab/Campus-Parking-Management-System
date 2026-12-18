#ifndef USER_H
#define USER_H

#include <string>

class User
{
protected:
    std::string userId;
    std::string name;
    std::string email;
    std::string phoneNumber;
    std::string passwordHash;
    bool isActive;

public:
    User(const std::string& userId, const std::string& name,
         const std::string& email, const std::string& phoneNumber,
         const std::string& passwordHash);
    virtual ~User() = default;

    std::string getUserId() const;
    std::string getName() const;
    std::string getEmail() const;
    std::string getPhoneNumber() const;
    bool getIsActive() const;

    void setName(const std::string& name);
    void setEmail(const std::string& email);
    void setPhoneNumber(const std::string& phoneNumber);
    void setActive(bool active);

    bool login(const std::string& email, const std::string& password) const;
    void logout();
    virtual std::string getRole() const = 0;
};

#endif
