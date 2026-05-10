#include "UserManager.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>

UserManager::UserManager(const std::string& filename) : filename(filename) {
    loadFromFile();
}

void UserManager::loadFromFile() {
    users.clear();
    std::ifstream file(filename);
    if (!file.is_open()) {
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string firstName, lastName, login, password, role;

        std::getline(ss, firstName, '|');
        std::getline(ss, lastName, '|');
        std::getline(ss, login, '|');
        std::getline(ss, password, '|');
        std::getline(ss, role, '|');

        users.push_back(User(firstName, lastName, login, password, role));
    }
    file.close();
}

void UserManager::saveToFile() const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл " << filename << " для записи!" << std::endl;
        return;
    }

    for (const auto& user : users) {
        file << user.getFirstName() << "|"
            << user.getLastName() << "|"
            << user.getLogin() << "|"
            << user.getPassword() << "|"
            << user.getRole() << "\n";
    }
    file.close();
}

bool UserManager::registerUser(const std::string& firstName, const std::string& lastName,
    const std::string& login, const std::string& password) {
    for (const auto& user : users) {
        if (user.getLogin() == login) {
            std::cout << "Ошибка: пользователь с логином '" << login << "' уже существует!" << std::endl;
            return false;
        }
    }

    users.push_back(User(firstName, lastName, login, password, "client"));
    saveToFile();
    std::cout << "Регистрация прошла успешно! Вы зарегистрированы как покупатель." << std::endl;
    return true;
}

bool UserManager::registerAdmin(const std::string& firstName, const std::string& lastName,
    const std::string& login, const std::string& password) {
    if (hasAdmin()) {
        std::cout << "Ошибка: администратор уже существует! Вы не можете зарегистрировать второго." << std::endl;
        return false;
    }

    for (const auto& user : users) {
        if (user.getLogin() == login) {
            std::cout << "Ошибка: пользователь с логином '" << login << "' уже существует!" << std::endl;
            return false;
        }
    }

    users.push_back(User(firstName, lastName, login, password, "admin"));
    saveToFile();
    std::cout << "Регистрация администратора прошла успешно!" << std::endl;
    return true;
}

User* UserManager::loginUser(const std::string& login, const std::string& password) {
    for (auto& user : users) {
        if (user.getLogin() == login && user.checkPassword(password)) {
            std::cout << "Добро пожаловать, " << user.getFirstName() << " " << user.getLastName() << "!" << std::endl;
            return &user;
        }
    }
    std::cout << "Ошибка: неверный логин или пароль!" << std::endl;
    return nullptr;
}

bool UserManager::hasAdmin() const {
    for (const auto& user : users) {
        if (user.getRole() == "admin") {
            return true;
        }
    }
    return false;
}

void UserManager::showAllUsers() const {
    if (users.empty()) {
        std::cout << "Нет зарегистрированных пользователей." << std::endl;
        return;
    }
    std::cout << "Список пользователей:" << std::endl;
    for (const auto& user : users) {
        user.display();
    }
}