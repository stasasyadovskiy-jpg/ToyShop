#include <iostream>
#include <string>
#include <limits>
#include "UserManager.h"
#include "Warehouse.h"
#include "Cart.h"
#include <Windows.h>

void showClientMenu(User& currentUser, Warehouse& warehouse, Cart& cart);
void showAdminMenu(User& currentUser, Warehouse& warehouse);
void showMainMenu();

void waitForEnter() {
    std::cout << "\nНажмите Enter для продолжения...";
    std::cin.get();
}

void showMainMenu() {
    std::cout << "\nДОБРО ПОЖАЛОВАТЬ В МАГАЗИН ДЕТСКИХ ИГРУШЕК ToyShop\n" << std::endl;
    std::cout << "1. Вход" << std::endl;
    std::cout << "2. Регистрация (покупатель)" << std::endl;
    std::cout << "3. Регистрация администратора (только если нет админа)" << std::endl;
    std::cout << "0. Выход" << std::endl;
    std::cout << "Ваш выбор: ";
}

void showClientMenu(User& currentUser, Warehouse& warehouse, Cart& cart) {
    int choice;

    while (true) {
        std::cout << "\nПОКУПАТЕЛЬ: " << currentUser.getLogin() << "\n" << std::endl;
        std::cout << "1. Просмотр каталога" << std::endl;
        std::cout << "2. Добавить товар в корзину" << std::endl;
        std::cout << "3. Управление корзиной" << std::endl;
        std::cout << "0. Выход (сохранение данных)" << std::endl;
        std::cout << "Ваш выбор: ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 0) {
            if (!cart.isEmpty()) {
                std::cout << "\nВнимание! В корзине остались товары. Возвращаем их на склад..." << std::endl;
                for (const auto& item : cart.getItems()) {
                    warehouse.updateQuantity(item.toyId, item.quantity);
                }
                cart.clear();
                std::cout << "Товары возвращены на склад." << std::endl;
            }
            std::cout << "До свидания, " << currentUser.getFirstName() << "!" << std::endl;
            break;
        }

        switch (choice) {
        case 1: {
            // Сначала показываем каталог (без сортировки, с количеством)
            std::cout << "\n=== ТЕКУЩИЙ КАТАЛОГ ТОВАРОВ ===\n" << std::endl;
            warehouse.showCatalog(true, 0);  // true - показываем количество

            // Теперь спрашиваем про сортировку
            char sortAnswer;
            std::cout << "Применить сортировку? (y/n): ";
            std::cin >> sortAnswer;
            std::cin.ignore();

            if (sortAnswer == 'y' || sortAnswer == 'Y') {
                int sortChoice;
                std::cout << "\nСортировка:\n";
                std::cout << "1 - По цене (возрастание)\n";
                std::cout << "2 - По цене (убывание)\n";
                std::cout << "Ваш выбор: ";
                std::cin >> sortChoice;
                std::cin.ignore();

                std::cout << "\n=== ОТСОРТИРОВАННЫЙ КАТАЛОГ ===\n" << std::endl;
                warehouse.showCatalog(false, sortChoice);  // false - скрываем количество при сортировке
            }
            waitForEnter();
            break;
        }
        case 2: {
            // Показываем каталог с количеством перед добавлением
            std::cout << "\n=== ДОСТУПНЫЕ ТОВАРЫ ===\n" << std::endl;
            warehouse.showCatalog(true, 0);

            int toyId, quantity;
            std::cout << "Введите ID игрушки: ";
            std::cin >> toyId;

            Toy* toy = warehouse.findToyById(toyId);
            if (toy == nullptr) {
                std::cout << "Товар с таким ID не найден!" << std::endl;
                waitForEnter();
                break;
            }

            std::cout << "Доступно на складе: " << warehouse.getQuantity(toyId) << " шт." << std::endl;
            std::cout << "Введите количество: ";
            std::cin >> quantity;

            if (quantity <= 0) {
                std::cout << "Количество должно быть больше 0!" << std::endl;
            }
            else if (warehouse.getQuantity(toyId) >= quantity) {
                if (warehouse.updateQuantity(toyId, -quantity)) {
                    cart.addItem(toyId, toy->getName(), toy->getPrice(), quantity);
                    std::cout << "Товар добавлен в корзину!" << std::endl;
                    std::cout << "Остаток на складе: " << warehouse.getQuantity(toyId) << " шт." << std::endl;
                }
            }
            else {
                std::cout << "Недостаточно товара на складе! Доступно: "
                    << warehouse.getQuantity(toyId) << std::endl;
            }
            waitForEnter();
            break;
        }
        case 3: {
            int subChoice;
            while (true) {
                std::cout << "\nУПРАВЛЕНИЕ КОРЗИНОЙ\n" << std::endl;
                std::cout << "1. Просмотр корзины" << std::endl;
                std::cout << "2. Удалить товар из корзины" << std::endl;
                std::cout << "3. Изменить количество товара в корзине" << std::endl;
                std::cout << "4. Оформить заказ (выдать чек)" << std::endl;
                std::cout << "0. Назад" << std::endl;
                std::cout << "Ваш выбор: ";
                std::cin >> subChoice;
                std::cin.ignore();

                if (subChoice == 0) break;

                switch (subChoice) {
                case 1:
                    cart.showCart();
                    waitForEnter();
                    break;

                case 2: {
                    cart.showCart();
                    if (cart.isEmpty()) {
                        waitForEnter();
                        break;
                    }
                    int toyId;
                    std::cout << "Введите ID товара для удаления: ";
                    std::cin >> toyId;

                    if (cart.hasItem(toyId)) {
                        int quantity = cart.getItemQuantity(toyId);
                        warehouse.updateQuantity(toyId, quantity);
                        cart.removeItem(toyId);
                        std::cout << "Товар удалён из корзины и возвращён на склад." << std::endl;
                    }
                    else {
                        std::cout << "Товар не найден в корзине!" << std::endl;
                    }
                    waitForEnter();
                    break;
                }

                case 3: {
                    cart.showCart();
                    if (cart.isEmpty()) {
                        waitForEnter();
                        break;
                    }
                    int toyId, newQuantity;
                    std::cout << "Введите ID товара: ";
                    std::cin >> toyId;

                    if (!cart.hasItem(toyId)) {
                        std::cout << "Товар не найден в корзине!" << std::endl;
                        waitForEnter();
                        break;
                    }

                    int oldQuantity = cart.getItemQuantity(toyId);
                    std::cout << "Текущее количество: " << oldQuantity << std::endl;
                    std::cout << "Введите новое количество: ";
                    std::cin >> newQuantity;

                    if (newQuantity <= 0) {
                        warehouse.updateQuantity(toyId, oldQuantity);
                        cart.removeItem(toyId);
                        std::cout << "Товар удалён из корзины." << std::endl;
                    }
                    else if (newQuantity > oldQuantity) {
                        int delta = newQuantity - oldQuantity;
                        if (warehouse.getQuantity(toyId) >= delta) {
                            warehouse.updateQuantity(toyId, -delta);
                            cart.updateQuantity(toyId, newQuantity);
                            std::cout << "Количество изменено. Добавлено в корзину ещё " << delta << " шт." << std::endl;
                        }
                        else {
                            std::cout << "Недостаточно товара на складе! Доступно: "
                                << warehouse.getQuantity(toyId) << std::endl;
                        }
                    }
                    else if (newQuantity < oldQuantity) {
                        int delta = oldQuantity - newQuantity;
                        warehouse.updateQuantity(toyId, delta);
                        cart.updateQuantity(toyId, newQuantity);
                        std::cout << "Количество изменено. Возвращено на склад " << delta << " шт." << std::endl;
                    }
                    waitForEnter();
                    break;
                }

                case 4: {
                    if (cart.isEmpty()) {
                        std::cout << "Корзина пуста!" << std::endl;
                    }
                    else {
                        cart.checkout(currentUser.getFirstName(),
                            currentUser.getLastName(),
                            currentUser.getLogin());
                        cart.clear();
                        std::cout << "Корзина очищена. Спасибо за покупку!" << std::endl;
                    }
                    waitForEnter();
                    break;
                }

                default:
                    std::cout << "Неверный выбор!" << std::endl;
                }
            }
            break;
        }
        default:
            std::cout << "Неверный выбор!" << std::endl;
        }
    }
}

void showAdminMenu(User& currentUser, Warehouse& warehouse) {
    int choice;

    while (true) {
        std::cout << "\nАДМИНИСТРАТОР: " << currentUser.getLogin() << "\n" << std::endl;
        std::cout << "1. Просмотр каталога (полный)" << std::endl;
        std::cout << "2. Добавить игрушку" << std::endl;
        std::cout << "3. Удалить игрушку" << std::endl;
        std::cout << "4. Изменить цену" << std::endl;
        std::cout << "5. Изменить количество на складе (+ или -)" << std::endl;
        std::cout << "0. Выход (сохранение данных)" << std::endl;
        std::cout << "Ваш выбор: ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 0) {
            std::cout << "До свидания, " << currentUser.getFirstName() << "!" << std::endl;
            break;
        }

        switch (choice) {
        case 1:
            warehouse.showCatalog(true, 0);
            waitForEnter();
            break;

        case 2: {
            std::string name, category;
            double price;
            int quantity;

            std::cout << "Название: ";
            std::getline(std::cin, name);
            std::cout << "Категория: ";
            std::getline(std::cin, category);
            std::cout << "Цена: ";
            std::cin >> price;
            std::cout << "Количество: ";
            std::cin >> quantity;

            warehouse.addToy(name, category, price, quantity);
            waitForEnter();
            break;
        }

        case 3: {
            warehouse.showCatalog(true, 0);
            int id;
            std::cout << "Введите ID игрушки для удаления: ";
            std::cin >> id;
            warehouse.removeToy(id);
            waitForEnter();
            break;
        }

        case 4: {
            warehouse.showCatalog(true, 0);
            int id;
            double newPrice;
            std::cout << "Введите ID игрушки: ";
            std::cin >> id;
            std::cout << "Новая цена: ";
            std::cin >> newPrice;
            warehouse.updatePrice(id, newPrice);
            waitForEnter();
            break;
        }

        case 5: {
            warehouse.showCatalog(true, 0);
            int id, delta;
            std::cout << "Введите ID игрушки: ";
            std::cin >> id;
            std::cout << "Введите количество (+ для добавления, - для удаления): ";
            std::cin >> delta;
            warehouse.updateQuantity(id, delta);
            waitForEnter();
            break;
        }

        default:
            std::cout << "Неверный выбор!" << std::endl;
        }
    }
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    UserManager userManager;
    Warehouse warehouse;
    Cart cart;

    int choice;

    while (true) {
        showMainMenu();
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 0) {
            std::cout << "До свидания!" << std::endl;
            break;
        }

        switch (choice) {
        case 1: {
            std::string login, password;
            std::cout << "Логин: ";
            std::getline(std::cin, login);
            std::cout << "Пароль: ";
            std::getline(std::cin, password);

            User* currentUser = userManager.loginUser(login, password);
            if (currentUser != nullptr) {
                if (currentUser->getRole() == "client") {
                    showClientMenu(*currentUser, warehouse, cart);
                }
                else if (currentUser->getRole() == "admin") {
                    showAdminMenu(*currentUser, warehouse);
                }
            }
            break;
        }
        case 2: {
            std::string firstName, lastName, login, password;
            std::cout << "Фамилия: ";
            std::getline(std::cin, lastName);
            std::cout << "Имя: ";
            std::getline(std::cin, firstName);
            std::cout << "Логин: ";
            std::getline(std::cin, login);
            std::cout << "Пароль: ";
            std::getline(std::cin, password);

            userManager.registerUser(firstName, lastName, login, password);
            break;
        }
        case 3: {
            if (userManager.hasAdmin()) {
                std::cout << "Администратор уже существует! Регистрация нового админа невозможна." << std::endl;
            }
            else {
                std::string firstName, lastName, login, password;
                std::cout << "Фамилия администратора: ";
                std::getline(std::cin, lastName);
                std::cout << "Имя администратора: ";
                std::getline(std::cin, firstName);
                std::cout << "Логин администратора: ";
                std::getline(std::cin, login);
                std::cout << "Пароль администратора: ";
                std::getline(std::cin, password);

                userManager.registerAdmin(firstName, lastName, login, password);
            }
            break;
        }
        default:
            std::cout << "Неверный выбор!" << std::endl;
        }
    }

    return 0;
}