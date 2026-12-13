# FinalProject_UstaGenk: Store & Product Marketplace

Data Structures final project (Topic 2, MLL-00) at Telkom University. A console marketplace written in C++ that manages stores and their products, and searches products by price.

## Data structures

| Structure | Used for |
|---|---|
| Multi Linked List | Stores (parent) and each store's products (child) |
| Binary Search Tree | Price index across all stores |

The BST stores **pointers** to the products in the linked list, not copies, so stock and details always stay in sync.

```
headToko -> [T01] ------------> [T02] -> ...
              |                   |
            [P01] -> [P02]      [P03] -> [P04]
              ^
              |
         BST nodes point here (ordered by price, then product code)
```

## Features

- Add, view, update and delete stores
- Add, view, update and delete products in a store
- Search products within a price range, sorted from cheapest
- Show the cheapest and most expensive product
- Find the store with the highest stock value (`price x stock`)
- Remove all out-of-stock products from a store

## Build and run

Requires a C++11 compiler such as `g++`.

```bash
g++ -std=c++11 main.cpp marketplace.cpp -o marketplace
./marketplace
```

On Windows, use `-o marketplace.exe` and run `marketplace.exe`.

## Menu

```
=== MARKETPLACE ===
1. Kelola data toko & produk       (manage stores and products)
2. Tampil semua toko & produk      (show all)
3. Cari produk rentang harga       (search by price range)
4. Termurah & termahal             (cheapest and most expensive)
5. Toko nilai stok tertinggi       (highest stock value)
6. Hapus produk stok 0             (remove out-of-stock products)
0. Keluar                          (exit)
```

The program starts with sample data: 2 stores (`T01`, `T02`) and 4 products (`P01` to `P04`).

## Project structure

| File | Contents |
|---|---|
| `marketplace.h` | Structs and function declarations |
| `marketplace.cpp` | Linked list, BST and business logic |
| `main.cpp` | Sample data and main menu |

## Design rules

1. Every new product goes into both the child list and the BST.
2. In the BST, lower prices go left. Equal prices are ordered by product code.
3. When deleting a product, remove it from the BST **first**, then from the list, then free it.

## Team UstaGenk

| Member | GitHub | Responsibility |
|---|---|---|
| Dzaky | [@dzaky4021](https://github.com/dzaky4021) | Multi Linked List and data management menu |
| Fadhil | [@Dorthykosmicky](https://github.com/Dorthykosmicky) | Binary Search Tree price index |
| Vendra | [@vendraaaAjaaa](https://github.com/vendraaaAjaaa) | Business logic, integration, main menu, testing |
