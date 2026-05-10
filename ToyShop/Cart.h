#ifndef CART_H
#define CART_H

#include <vector>
#include <string>
#include <iostream>
#include <iomanip>

struct CartItem {
    int toyId;
    std::string name;
    double price;
    int quantity;

    CartItem(int id, const std::string& n, double p, int q)
        : toyId(id), name(n), price(p), quantity(q) {
    }
};

class Cart {
private:
    std::vector<CartItem> items;
    static int lastOrderNumber;

public:
    void addItem(int toyId, const std::string& name, double price, int quantity);
    bool removeItem(int toyId);
    bool updateQuantity(int toyId, int newQuantity);
    bool hasItem(int toyId) const;
    int getItemQuantity(int toyId) const;
    const std::vector<CartItem>& getItems() const { return items; }
    void showCart() const;
    double getTotalPrice() const;
    void clear();
    bool isEmpty() const;
    static int getNextOrderNumber();
    void checkout(const std::string& firstName, const std::string& lastName,
        const std::string& login) const;
};

#endif