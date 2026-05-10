#ifndef USERMANAGER_H
#define USERMANAGER_H

#include <vector>
#include <string>
#include "User.h"

class UserManager {
private:
    std::vector<User> users;
    std::string filename;

    void loadFromFile();
    void saveToFile() const;

public:
    UserManager(const std::string& filename = "users.txt");

    bool registerUser(const std::string& firstName, const std::string& lastName,
        const std::string& login, const std::string& password);

    bool registerAdmin(const std::string& firstName, const std::string& lastName,
        const std::string& login, const std::string& password);

    User* loginUser(const std::string& login, const std::string& password);

    bool hasAdmin() const;

    void showAllUsers() const;
};

#endif