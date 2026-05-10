#ifndef USER_H
#define USER_H

#include <string>

class User {
private:
    std::string firstName;
    std::string lastName;
    std::string login;
    std::string password;
    std::string role;   // "client" или "admin"

public:
    // Конструкторы
    User();
    User(const std::string& firstName, const std::string& lastName,
        const std::string& login, const std::string& password,
        const std::string& role);

    // Геттеры
    std::string getFirstName() const;
    std::string getLastName() const;
    std::string getLogin() const;
    std::string getPassword() const;
    std::string getRole() const;

    // Проверка пароля
    bool checkPassword(const std::string& pass) const;

    // Вывод информации о пользователе
    void display() const;
};

#endif