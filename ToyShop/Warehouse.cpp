#include "Warehouse.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>

Warehouse::Warehouse(const std::string& filename) : filename(filename), nextId(1) {
    loadFromFile();
}

void Warehouse::loadFromFile() {
    toys.clear();
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Файл " << filename << " не найден. Создаю тестовые данные..." << std::endl;
        addToy("LEGO City", "Конструктор", 2499.99, 10);
        addToy("Barbie", "Кукла", 1599.50, 5);
        addToy("Hot Wheels", "Машинка", 499.99, 15);
        addToy("Медвежонок", "Мягкая игрушка", 899.00, 3);
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idStr, name, category, priceStr, quantityStr;

        std::getline(ss, idStr, '|');
        std::getline(ss, name, '|');
        std::getline(ss, category, '|');
        std::getline(ss, priceStr, '|');
        std::getline(ss, quantityStr, '|');

        int id = std::stoi(idStr);
        double price = std::stod(priceStr);
        int quantity = std::stoi(quantityStr);

        toys.push_back(Toy(id, name, category, price, quantity));

        if (id >= nextId) {
            nextId = id + 1;
        }
    }
    file.close();
}

void Warehouse::saveToFile() const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось открыть файл " << filename << " для записи!" << std::endl;
        return;
    }

    for (const auto& toy : toys) {
        file << toy.getId() << "|"
            << toy.getName() << "|"
            << toy.getCategory() << "|"
            << toy.getPrice() << "|"
            << toy.getQuantity() << "\n";
    }
    file.close();
}

void Warehouse::addToy(const std::string& name, const std::string& category,
    double price, int quantity) {
    toys.push_back(Toy(nextId++, name, category, price, quantity));
    saveToFile();
    std::cout << "Игрушка добавлена. ID: " << (nextId - 1) << std::endl;
}

bool Warehouse::removeToy(int id) {
    auto it = std::find_if(toys.begin(), toys.end(), [id](const Toy& t) {
        return t.getId() == id;
        });

    if (it != toys.end()) {
        toys.erase(it);
        saveToFile();
        std::cout << "Игрушка с ID " << id << " удалена." << std::endl;
        return true;
    }

    std::cout << "Игрушка с ID " << id << " не найдена." << std::endl;
    return false;
}

bool Warehouse::updatePrice(int id, double newPrice) {
    Toy* toy = findToyById(id);
    if (toy) {
        toy->setPrice(newPrice);
        saveToFile();
        std::cout << "Цена изменена. Новая цена: " << newPrice << " руб." << std::endl;
        return true;
    }
    std::cout << "Игрушка с ID " << id << " не найдена." << std::endl;
    return false;
}

bool Warehouse::updateQuantity(int id, int delta) {
    Toy* toy = findToyById(id);
    if (!toy) {
        std::cout << "Игрушка с ID " << id << " не найдена." << std::endl;
        return false;
    }

    int newQuantity = toy->getQuantity() + delta;
    if (newQuantity < 0) {
        std::cout << "Ошибка: недостаточно товара на складе! Доступно: " << toy->getQuantity() << std::endl;
        return false;
    }

    toy->setQuantity(newQuantity);
    saveToFile();

    if (delta > 0) {
        std::cout << "Добавлено " << delta << " шт. Новое количество: " << newQuantity << std::endl;
    }
    else if (delta < 0) {
        std::cout << "Списано " << (-delta) << " шт. Остаток: " << newQuantity << std::endl;
    }
    return true;
}

Toy* Warehouse::findToyById(int id) {
    auto it = std::find_if(toys.begin(), toys.end(), [id](const Toy& t) {
        return t.getId() == id;
        });
    if (it != toys.end()) {
        return &(*it);
    }
    return nullptr;
}

int Warehouse::getQuantity(int id) const {
    auto it = std::find_if(toys.begin(), toys.end(), [id](const Toy& t) {
        return t.getId() == id;
        });
    if (it != toys.end()) {
        return it->getQuantity();
    }
    return 0;
}

void Warehouse::showCatalog(bool fullInfo, int sortMode) const {
    if (toys.empty()) {
        std::cout << "Каталог пуст." << std::endl;
        return;
    }

    std::vector<Toy> sortedToys = toys;

    if (sortMode == 1) {
        std::sort(sortedToys.begin(), sortedToys.end(), [](const Toy& a, const Toy& b) {
            return a.getPrice() < b.getPrice();
            });
        std::cout << "\n=== КАТАЛОГ (сортировка по цене: возрастание) ===\n" << std::endl;
    }
    else if (sortMode == 2) {
        std::sort(sortedToys.begin(), sortedToys.end(), [](const Toy& a, const Toy& b) {
            return a.getPrice() > b.getPrice();
            });
        std::cout << "\n=== КАТАЛОГ (сортировка по цене: убывание) ===\n" << std::endl;
    }
    else {
        std::cout << "\n=== КАТАЛОГ ТОВАРОВ ===\n" << std::endl;
    }

    std::cout << std::left << std::setw(5) << "ID"
        << std::setw(20) << "Название"
        << std::setw(15) << "Категория"
        << std::setw(10) << "Цена";

    if (fullInfo) {
        std::cout << std::setw(10) << "Кол-во";
    }
    std::cout << std::endl;
    std::cout << "----------------------------------------";
    if (fullInfo) std::cout << "---------";
    std::cout << std::endl;

    for (const auto& toy : sortedToys) {
        std::cout << std::left << std::setw(5) << toy.getId()
            << std::setw(20) << toy.getName()
            << std::setw(15) << toy.getCategory()
            << std::setw(10) << toy.getPrice();

        if (fullInfo) {
            std::cout << std::setw(10) << toy.getQuantity();
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

void Warehouse::showAllToys() const {
    showCatalog(true, 0);
}

int Warehouse::getNextId() const {
    return nextId;
}