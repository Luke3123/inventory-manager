#include "inventory.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>

const int MAX_NUMBER = 1000000;

static std::string lower(std::string text) {
    for (char& c : text)
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    return text;
}

static void validate(const Product& p) {
    if (p.name.empty() || p.category.empty()) throw InventoryError{"emptyField"};
    // tab separates the columns in the file
    if ((p.name + p.category).find_first_of("\t\r\n") != std::string::npos) throw InventoryError{"tab"};
    if (p.cents < 0 || p.quantity < 0 || p.minimum < 0 || p.quantity > MAX_NUMBER) throw InventoryError{"number"};
}

Inventory::Inventory(std::string file) : file(std::move(file)) {
    std::ifstream in(this->file);
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream columns(line);
        Product p;
        columns >> p.id >> p.cents >> p.quantity >> p.minimum;
        columns.ignore();
        std::getline(columns, p.name, '\t');
        std::getline(columns, p.category);
        if (columns.fail()) throw InventoryError{"file"};
        products.push_back(p);
    }
}

// writes to another file first, so an error here does not destroy the data
void Inventory::save(const std::vector<Product>& updated) {
    std::string temporary = "products.tmp";
    std::ofstream out(temporary);
    for (const Product& p : updated)
        out << p.id << '\t' << p.cents << '\t' << p.quantity << '\t' << p.minimum << '\t' << p.name << '\t' << p.category << '\n';
    out.close();
    std::error_code error;
    if (out) std::filesystem::rename(temporary, file, error);
    if (!out || error) throw InventoryError{"file"};
    products = updated;
}

size_t Inventory::position(int id) const {
    for (size_t i = 0; i < products.size(); i++)
        if (products[i].id == id) return i;
    throw InventoryError{"notFound"};
}

const Product& Inventory::get(int id) const { return products[position(id)]; }

int Inventory::add(Product product) {
    validate(product);
    product.id = 1;
    for (const Product& p : products) product.id = std::max(product.id, p.id + 1);
    auto updated = products;
    updated.push_back(product);
    save(updated);
    return product.id;
}

void Inventory::edit(const Product& product) {
    validate(product);
    auto updated = products;
    updated[position(product.id)] = product;
    save(updated);
}

void Inventory::remove(int id) {
    auto updated = products;
    updated.erase(updated.begin() + position(id));
    save(updated);
}

void Inventory::changeStock(int id, int amount) {
    Product p = get(id);
    if (p.quantity + amount < 0) throw InventoryError{"noStock"};
    p.quantity += amount;
    edit(p);
}

std::vector<Product> Inventory::search(const std::string& text, bool onlyLow) const {
    std::vector<Product> found;
    for (const Product& p : products) {
        bool matches = lower(p.name + "\t" + p.category).find(lower(text)) != std::string::npos;
        if (matches && (!onlyLow || p.low())) found.push_back(p);
    }
    return found;
}

long long Inventory::totalCents() const {
    long long total = 0;
    for (const Product& p : products) total += p.cents * p.quantity;
    return total;
}

int parseNumber(const std::string& text) {
    if (text.empty() || text.size() > 7 || text.find_first_not_of("0123456789") != std::string::npos)
        throw InventoryError{"number"};
    int number = std::stoi(text);
    if (number > MAX_NUMBER) throw InventoryError{"number"};
    return number;
}

long long parsePrice(const std::string& text) {
    size_t dot = text.find_first_of(".,");
    long long cents = parseNumber(text.substr(0, dot)) * 100LL;
    if (dot == std::string::npos) return cents;
    std::string decimals = text.substr(dot + 1);
    if (decimals.size() == 1) decimals += "0";
    if (decimals.size() != 2) throw InventoryError{"number"};
    return cents + parseNumber(decimals);
}
