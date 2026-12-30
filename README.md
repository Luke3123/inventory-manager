# Inventory manager

[Português](README.pt-BR.md)

Terminal program in C++ to control the stock of a small store: add, edit, remove and search products, register what comes in and goes out, and see what is running low.

```
Id   Name                      Category          Price       Stock
1    Coffee                    Drinks            25.90       40
2    Mouse                     Tech              89.90       4  LOW
```

The products are saved in `products.txt`, in the folder where you run it. It works in English and Portuguese (option `l`).

## How to run

You need CMake and a C++ compiler (on Windows, Visual Studio with C++).

```
git clone https://github.com/Luke3123/inventory-manager.git
cd inventory-manager
cmake -B build
cmake --build build --config Release
```

Windows: `.\build\Release\inventory.exe`
Linux: `./build/inventory`

I only tested it on Windows.

## Tests

```
ctest --test-dir build -C Release --output-on-failure
```

## How it works

`inventory.cpp` has the rules and the file, `main.cpp` is the menu and `lang.h` has the texts. Prices are stored in cents, because `double` loses precision with money.

The search does not ignore accents, so "cafe" does not find "café".

Lucas Freitas da Cruz
