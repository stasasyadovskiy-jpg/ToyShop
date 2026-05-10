#include "Toy.h"

Toy::Toy() : id(0), name(""), category(""), price(0.0), quantity(0) {}

Toy::Toy(int id, const std::string& name, const std::string& category,
    double price, int quantity)
    : id(id), name(name), category(category), price(price), quantity(quantity) {
}

int Toy::getId() const { return id; }
std::string Toy::getName() const { return name; }
std::string Toy::getCategory() const { return category; }
double Toy::getPrice() const { return price; }
int Toy::getQuantity() const { return quantity; }

void Toy::setName(const std::string& name) { this->name = name; }
void Toy::setCategory(const std::string& category) { this->category = category; }
void Toy::setPrice(double price) { this->price = price; }
void Toy::setQuantity(int quantity) { this->quantity = quantity; }

void Toy::display(bool fullInfo) const {
    std::cout << std::left << std::setw(5) << id
        << std::setw(20) << name
        << std::setw(15) << category
        << std::setw(10) << price
        << std::setw(10) << quantity << std::endl;
}

void Toy::displayForCatalog() const {
    std::cout << std::left << std::setw(5) << id
        << std::setw(20) << name
        << std::setw(15) << category
        << std::setw(10) << price
        << std::setw(10) << quantity << std::endl;
}