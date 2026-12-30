#include <fstream>
#include <iostream>

#include "inventory.h"
#include "lang.h"

#ifdef _WIN32
#include <windows.h>
#endif

bool portuguese = false;
Texts texts = EN;

struct EndOfInput {};

std::string ask(const std::string& label, const std::string& current = "") {
    std::cout << label << (current.empty() ? "" : " [" + current + "]") << ": ";
    std::string answer;
    if (!std::getline(std::cin, answer)) throw EndOfInput{};
    return answer.empty() ? current : answer;
}

std::string money(long long cents) {
    std::string decimals = std::to_string(100 + cents % 100).substr(1);
    return std::to_string(cents / 100) + (portuguese ? "," : ".") + decimals;
}

// setw counts bytes, so words with accents would break the columns
std::string column(const std::string& text, int width) {
    int size = 0;
    for (char c : text)
        if ((c & 0xC0) != 0x80) size++;
    return text + std::string(size < width ? width - size : 1, ' ');
}

void show(const std::vector<Product>& products) {
    if (products.empty()) {
        std::cout << texts["none"] << "\n";
        return;
    }
    std::cout << column(texts["id"], 5) << column(texts["name"], 26) << column(texts["category"], 18)
              << column(texts["price"], 12) << texts["quantity"] << "\n";
    for (const Product& p : products)
        std::cout << column(std::to_string(p.id), 5) << column(p.name, 26) << column(p.category, 18)
                  << column(money(p.cents), 12) << p.quantity << (p.low() ? "  " + texts["low"] : "") << "\n";
}

void fill(Product& p) {
    p.name = ask(texts["name"], p.name);
    p.category = ask(texts["category"], p.category);
    p.cents = parsePrice(ask(texts["price"], p.id ? money(p.cents) : ""));
    if (!p.id) p.quantity = parseNumber(ask(texts["quantity"]));
    p.minimum = parseNumber(ask(texts["minimum"], p.id ? std::to_string(p.minimum) : ""));
}

// returns false to close the program
bool run(Inventory& inventory, const std::string& option) {
    if (option == "0") return false;

    if (option == "1") {
        show(inventory.search(""));
    } else if (option == "2") {
        show(inventory.search(ask(texts["text"])));
    } else if (option == "3") {
        show(inventory.search("", true));
    } else if (option == "4") {
        Product p;
        fill(p);
        inventory.add(p);
        std::cout << texts["saved"] << "\n";
    } else if (option == "5") {
        Product p = inventory.get(parseNumber(ask(texts["id"])));
        std::cout << texts["keep"] << "\n";
        fill(p);
        inventory.edit(p);
        std::cout << texts["saved"] << "\n";
    } else if (option == "6") {
        Product p = inventory.get(parseNumber(ask(texts["id"])));
        bool sure = ask(texts["sure"] + " \"" + p.name + "\"") == texts["yes"];
        if (sure) inventory.remove(p.id);
        std::cout << texts[sure ? "saved" : "cancelled"] << "\n";
    } else if (option == "7" || option == "8") {
        int id = parseNumber(ask(texts["id"]));
        int amount = parseNumber(ask(texts["amount"]));
        inventory.changeStock(id, option == "7" ? amount : -amount);
        show({inventory.get(id)});
    } else if (option == "9") {
        std::cout << texts["count"] << inventory.search("").size() << "\n"
                  << texts["lowCount"] << inventory.search("", true).size() << "\n"
                  << texts["total"] << money(inventory.totalCents()) << "\n";
    } else if (option == "l") {
        portuguese = !portuguese;
        texts = portuguese ? PT : EN;
        std::ofstream("config.txt") << (portuguese ? "pt" : "en");
    } else {
        throw InventoryError{"invalidOption"};
    }
    return true;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    std::string saved;
    std::ifstream("config.txt") >> saved;
    portuguese = saved == "pt";
    texts = portuguese ? PT : EN;

    try {
        Inventory inventory("products.txt");
        std::cout << texts["title"] << "\n";
        bool open = true;
        while (open) {
            std::cout << "\n" << texts["menu"] << "\n";
            try {
                open = run(inventory, ask(texts["option"]));
            } catch (const InventoryError& error) {
                std::cout << texts["error"] << texts[error.key] << "\n";
            }
        }
    } catch (const EndOfInput&) {
        std::cout << "\n";
    } catch (const InventoryError& error) {
        std::cout << texts["error"] << texts[error.key] << "\n";
        return 1;
    }
}
