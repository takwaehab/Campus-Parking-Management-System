#ifndef USER_CONTROLLER_H
#define USER_CONTROLLER_H

#include "../Models/User.h"
#include <memory>
#include <string>
#include <vector>

class UserController
{
private:
    std::vector<std::unique_ptr<User>> users;

public:
    bool addUser(std::unique_ptr<User> user);
    User* findUserById(const std::string& userId) const;
    User* findUserByEmail(const std::string& email) const;
    User* authenticate(const std::string& email, const std::string& password) const;
    bool deactivateUser(const std::string& userId);
    bool activateUser(const std::string& userId);
    bool removeUser(const std::string& userId);
    std::size_t getUserCount() const;
    const std::vector<std::unique_ptr<User>>& getAllUsers() const;
};

#endif
