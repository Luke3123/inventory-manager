#pragma once
#include <string>
#include <vector>

struct Product {
    int id = 0;
    std::string name;
    std::string category;
    long long cents = 0;  // price in cents, double loses precision with money
    int quantity = 0;
    int minimum = 0;

    bool low() const { return quantity <= minimum; }
};

// key of the message in lang.h
struct InventoryError {
    std::string key;
};

class Inventory {
public:
    explicit Inventory(std::string file);  // loads the file if it exists

    int add(Product product);  // returns the new id
    void edit(const Product& product);
    void remove(int id);
    void changeStock(int id, int amount);  // negative takes from the stock
    const Product& get(int id) const;

    std::vector<Product> search(const std::string& text, bool onlyLow = false) const;
    long long totalCents() const;

private:
    std::string file;
    std::vector<Product> products;

    size_t position(int id) const;
    void save(const std::vector<Product>& updated);
};

long long parsePrice(const std::string& text);  // "12.50" or "12,50"
int parseNumber(const std::string& text);       // only 0 or more
