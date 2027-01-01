# Controle de estoque

[English](README.md)

Programa de terminal em C++ para controlar o estoque de uma loja pequena: cadastra, edita, remove e busca produtos, registra entradas e saídas e mostra o que está acabando.

```
Id   Nome                      Categoria         Preço       Estoque
1    Café                      Bebidas           25,90       40
2    Mouse                     Tecnologia        89,90       4  BAIXO
```

Os produtos ficam no `products.txt`, na pasta onde você roda o programa. Funciona em português e inglês (opção `l`).

## Como rodar

Precisa do CMake e de um compilador C++ (no Windows, o Visual Studio com C++).

```
git clone https://github.com/lukasscruzz/inventory-manager.git
cd inventory-manager
cmake -B build
cmake --build build --config Release
```

Windows: `.\build\Release\inventory.exe`
Linux: `./build/inventory`

Testado só no Windows.

## Testes

```
ctest --test-dir build -C Release --output-on-failure
```

## Como funciona

O `inventory.cpp` tem as regras e o arquivo, o `main.cpp` é o menu e o `lang.h` tem os textos. Os preços são guardados em centavos, porque `double` perde precisão com dinheiro.

A busca não ignora acentos, então "cafe" não encontra "café".

Lucas Freitas da Cruz
