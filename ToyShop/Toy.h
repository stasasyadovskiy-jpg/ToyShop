#ifndef TOY_H
#define TOY_H

#include <string>
#include <iostream>
#include <iomanip>

class Toy {
private:
    int id;
    std::string name;
    std::string category;
    double price;
    int quantity;

public:
    Toy();
    Toy(int id, const std::string& name, const std::string& category,
        double price, int quantity);

    int getId() const;
    std::string getName() const;
    std::string getCategory() const;
    double getPrice() const;
    int getQuantity() const;

    void setName(const std::string& name);
    void setCategory(const std::string& category);
    void setPrice(double price);
    void setQuantity(int quantity);

    void display(bool fullInfo = false) const;
    void displayForCatalog() const;
};

#endif