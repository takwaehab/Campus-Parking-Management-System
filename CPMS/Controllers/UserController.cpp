#include "UserController.h"
#include <utility>

bool UserController::addUser(std::unique_ptr<User> user)
{
    if (!user || findUserById(user->getUserId()) || findUserByEmail(user->getEmail()))
        return false;
    users.push_back(std::move(user));
    return true;
}

User* UserController::findUserById(const std::string& id) const
{
    for (const auto& user : users)
        if (user && user->getUserId() == id) return user.get();
    return nullptr;
}

User* UserController::findUserByEmail(const std::string& email) const
{
    for (const auto& user : users)
        if (user && user->getEmail() == email) return user.get();
    return nullptr;
}

User* UserController::authenticate(const std::string& email, const std::string& password) const
{
    User* user = findUserByEmail(email);
    return (user && user->login(email, password)) ? user : nullptr;
}

bool UserController::deactivateUser(const std::string& id)
{
    User* user = findUserById(id);
    if (!user) return false;
    user->setActive(false);
    return true;
}

bool UserController::activateUser(const std::string& id)
{
    User* user = findUserById(id);
    if (!user) return false;
    user->setActive(true);
    return true;
}

bool UserController::removeUser(const std::string& id)
{
    for (auto it = users.begin(); it != users.end(); ++it)
        if (*it && (*it)->getUserId() == id) { users.erase(it); return true; }
    return false;
}

std::size_t UserController::getUserCount() const { return users.size(); }
const std::vector<std::unique_ptr<User>>& UserController::getAllUsers() const { return users; }
