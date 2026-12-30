#include <cstdio>
#include <fstream>
#include <iostream>

#include "inventory.h"
#include "lang.h"

int failed = 0;
const std::string FILE_NAME = "test-products.txt";

void check(bool ok, const std::string& name) {
    if (!ok) failed++;
    std::cout << (ok ? "ok    " : "FAIL  ") << name << "\n";
}

template <class Action>
void fails(Action action, const std::string& key, const std::string& name) {
    std::string got;
    try {
        action();
    } catch (const InventoryError& error) {
        got = error.key;
    }
    check(got == key, name);
}

int main() {
    std::remove(FILE_NAME.c_str());
    {
        Inventory inventory(FILE_NAME);
        check(inventory.add({0, "Café torrado", "Bebidas", 2590, 10, 3}) == 1, "first id is 1");
        check(inventory.add({0, "Mouse", "Tech", 5000, 2, 2}) == 2, "second id is 2");
        inventory.changeStock(1, -4);
        check(inventory.get(1).quantity == 6, "stock out");
        fails([&] { inventory.changeStock(1, -7); }, "noStock", "cannot take more than it has");
        check(inventory.get(1).quantity == 6, "stock is the same after the error");
        fails([&] { inventory.add({0, "", "x", 1, 1, 1}); }, "emptyField", "name is required");
        fails([&] { inventory.add({0, "a\tb", "x", 1, 1, 1}); }, "tab", "tab is not allowed");
        fails([&] { inventory.get(99); }, "notFound", "unknown id");
    }

    Inventory inventory(FILE_NAME);  // opens again to test the file
    check(inventory.get(1).name == "Café torrado", "name was saved");
    check(inventory.get(1).category == "Bebidas", "category was saved");
    check(inventory.search("MOUSE").size() == 1, "search ignores upper case");
    check(inventory.search("beb").size() == 1, "search by category");
    check(inventory.search("", true).size() == 1, "low stock");
    check(inventory.totalCents() == 6 * 2590 + 2 * 5000, "total value");

    Product mouse = inventory.get(2);
    mouse.name = "Wireless mouse";
    inventory.edit(mouse);
    check(inventory.get(2).name == "Wireless mouse", "edit");
    inventory.remove(1);
    fails([&] { inventory.get(1); }, "notFound", "remove");

    std::ofstream(FILE_NAME) << "not a product\n";
    fails([] { Inventory broken(FILE_NAME); }, "file", "damaged file");
    std::remove(FILE_NAME.c_str());

    check(parsePrice("12.5") == 1250 && parsePrice("12,05") == 1205 && parsePrice("7") == 700, "prices");
    for (std::string text : {"", "-1", "abc", "1.234", "1.", "99999999999"})
        fails([&] { parsePrice(text); }, "number", "invalid price \"" + text + "\"");

    check(EN.size() == PT.size(), "same number of texts");
    for (const auto& text : EN) check(PT.count(text.first) == 1, "PT has " + text.first);

    std::cout << "\n" << failed << " failed\n";
    return failed;
}
