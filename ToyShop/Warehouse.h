#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <vector>
#include <string>
#include "Toy.h"

class Warehouse {
private:
    std::vector<Toy> toys;
    int nextId;
    std::string filename;

    void loadFromFile();
    void saveToFile() const;

public:
    Warehouse(const std::string& filename = "toys.txt");

    void addToy(const std::string& name, const std::string& category,
        double price, int quantity);
    bool removeToy(int id);
    bool updatePrice(int id, double newPrice);
    bool updateQuantity(int id, int delta);

    Toy* findToyById(int id);
    int getQuantity(int id) const;

    void showCatalog(bool fullInfo = false, int sortMode = 0) const;

    int getNextId() const;
    void showAllToys() const;
};

#endif