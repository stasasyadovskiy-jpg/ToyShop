#define _CRT_SECURE_NO_WARNINGS
#include "Cart.h"
#include <ctime>
#include <algorithm>

int Cart::lastOrderNumber = 1000;

int Cart::getNextOrderNumber() {
    return ++lastOrderNumber;
}

void Cart::addItem(int toyId, const std::string& name, double price, int quantity) {
    for (auto& item : items) {
        if (item.toyId == toyId) {
            item.quantity += quantity;
            return;
        }
    }
    items.push_back(CartItem(toyId, name, price, quantity));
}

bool Cart::removeItem(int toyId) {
    auto it = std::find_if(items.begin(), items.end(), [toyId](const CartItem& item) {
        return item.toyId == toyId;
        });

    if (it != items.end()) {
        items.erase(it);
        return true;
    }
    return false;
}

bool Cart::updateQuantity(int toyId, int newQuantity) {
    for (auto& item : items) {
        if (item.toyId == toyId) {
            if (newQuantity <= 0) {
                items.erase(items.begin() + (&item - &items[0]));
            }
            else {
                item.quantity = newQuantity;
            }
            return true;
        }
    }
    return false;
}

bool Cart::hasItem(int toyId) const {
    for (const auto& item : items) {
        if (item.toyId == toyId) {
            return true;
        }
    }
    return false;
}

int Cart::getItemQuantity(int toyId) const {
    for (const auto& item : items) {
        if (item.toyId == toyId) {
            return item.quantity;
        }
    }
    return 0;
}

void Cart::showCart() const {
    if (items.empty()) {
        std::cout << "\nКорзина пуста.\n" << std::endl;
        return;
    }

    std::cout << "\n==================== ВАША КОРЗИНА ====================\n" << std::endl;
    std::cout << std::left << std::setw(5) << "ID"
        << std::setw(20) << "Название"
        << std::setw(10) << "Цена"
        << std::setw(10) << "Кол-во"
        << std::setw(15) << "Сумма" << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    for (const auto& item : items) {
        double sum = item.price * item.quantity;
        std::cout << std::left << std::setw(5) << item.toyId
            << std::setw(20) << item.name
            << std::setw(10) << item.price
            << std::setw(10) << item.quantity
            << std::setw(15) << sum << std::endl;
    }

    std::cout << "\nИТОГО: " << getTotalPrice() << " руб.\n" << std::endl;
    std::cout << "========================================================\n" << std::endl;
}

double Cart::getTotalPrice() const {
    double total = 0;
    for (const auto& item : items) {
        total += item.price * item.quantity;
    }
    return total;
}

void Cart::clear() {
    items.clear();
}

bool Cart::isEmpty() const {
    return items.empty();
}

void Cart::checkout(const std::string& firstName, const std::string& lastName,
    const std::string& login) const {
    if (items.empty()) {
        std::cout << "\nКорзина пуста! Нечего оформлять.\n" << std::endl;
        return;
    }

    int orderNumber = getNextOrderNumber();

    time_t now = time(nullptr);
    char* dt = ctime(&now);

    std::cout << "\n==================== ЧЕК ДЛЯ ОПЛАТЫ ====================\n" << std::endl;
    std::cout << "НОМЕР ЗАКАЗА: " << orderNumber << std::endl;
    std::cout << "Покупатель: " << firstName << " " << lastName << " (логин: " << login << ")" << std::endl;
    std::cout << "Дата и время: " << dt << std::endl;

    std::cout << "\nТовары:\n" << std::endl;
    std::cout << std::left << std::setw(5) << "ID"
        << std::setw(20) << "Название"
        << std::setw(10) << "Цена"
        << std::setw(10) << "Кол-во"
        << std::setw(15) << "Сумма" << std::endl;
    std::cout << "--------------------------------------------------------" << std::endl;

    for (const auto& item : items) {
        double sum = item.price * item.quantity;
        std::cout << std::left << std::setw(5) << item.toyId
            << std::setw(20) << item.name
            << std::setw(10) << item.price
            << std::setw(10) << item.quantity
            << std::setw(15) << sum << std::endl;
    }

    std::cout << "\nИТОГО: " << getTotalPrice() << " руб." << std::endl;
    std::cout << "\n=========================================================" << std::endl;
    std::cout << "С данным чеком подойдите на кассу для оплаты." << std::endl;
    std::cout << "=========================================================\n" << std::endl;
}