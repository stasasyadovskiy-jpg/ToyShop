#include "User.h"
#include <iostream>

User::User() : firstName(""), lastName(""), login(""), password(""), role("client") {}

User::User(const std::string& firstName, const std::string& lastName,
    const std::string& login, const std::string& password,
    const std::string& role)
    : firstName(firstName), lastName(lastName), login(login),
    password(password), role(role) {
}

std::string User::getFirstName() const { return firstName; }
std::string User::getLastName() const { return lastName; }
std::string User::getLogin() const { return login; }
std::string User::getPassword() const { return password; }
std::string User::getRole() const { return role; }

bool User::checkPassword(const std::string& pass) const {
    return password == pass;
}

void User::display() const {
    std::cout << firstName << " " << lastName << " (" << login << ", " << role << ")" << std::endl;
}