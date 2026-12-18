#include "User.h"

User::User(const std::string& userId, const std::string& name,
           const std::string& email, const std::string& phoneNumber,
           const std::string& passwordHash)
    : userId(userId), name(name), email(email), phoneNumber(phoneNumber),
      passwordHash(passwordHash), isActive(true) {}

std::string User::getUserId() const { return userId; }
std::string User::getName() const { return name; }
std::string User::getEmail() const { return email; }
std::string User::getPhoneNumber() const { return phoneNumber; }
bool User::getIsActive() const { return isActive; }

void User::setName(const std::string& value) { name = value; }
void User::setEmail(const std::string& value) { email = value; }
void User::setPhoneNumber(const std::string& value) { phoneNumber = value; }
void User::setActive(bool active) { isActive = active; }

bool User::login(const std::string& enteredEmail, const std::string& password) const
{
    return isActive && email == enteredEmail && passwordHash == password;
}

void User::logout()
{
    // Session state is managed by the application/controller layer.
}
