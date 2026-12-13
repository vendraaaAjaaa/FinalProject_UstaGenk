// ============================================================================
// marketplace.cpp - Implementasi fungsi
//  Dzaky  : Multi Linked List (CRUD toko & produk)
//  Fadhil : Binary Search Tree
//  Vendra : Business Logic & Integrasi
// ============================================================================
#include <iostream>
#include "marketplace.h"
using namespace std;

Toko* headToko = nullptr;
NodeBST* root = nullptr;

// ============================ HELPER BERSAMA ================================
void cetakProduk(const Produk* p, const Toko* t) {
    cout << "[" << p->kode << "] " << p->nama << " | " << p->kategori
         << " | Rp" << p->harga << " | stok " << p->stok
         << " | Toko: " << t->nama << " (" << t->kota << ")\n";
}

// ============================================================================
//                         DZAKY : MULTI LINKED LIST
// ============================================================================
// ---- Toko (Parent) ----
void tambahToko(const string& id, const string& nama, const string& kota, float rating) {
     if (cariToko(id)) {
        cout << "ID toko '" << id << "' sudah ada.\n";
        return;
    }
    Toko* baru = new Toko{id, nama, kota, rating, nullptr, nullptr};
    if (!headToko) {
        headToko = baru;
    } else {
        Toko* t = headToko;
        while (t->next) t = t->next;
        t->next = baru;
    }
    cout << "Toko '" << nama << "' ditambahkan.\n";
}
void tampilSemuaToko() {
    if (!headToko) {
        cout << "Belum ada toko.\n";
        return;
    }
    for (Toko* t = headToko; t; t = t->next) {
        cout << "[" << t->id << "] " << t->nama << " | " << t->kota
             << " | rating " << t->rating << "\n";
        if (!t->child) {
            cout << "    (belum ada produk)\n";
            continue;
        }
        for (Produk* p = t->child; p; p = p->next) {
            cout << "    ";
            cetakProduk(p, t);
        }
    }
}
Toko* cariToko(const string& id) {
    for (Toko* t = headToko; t; t = t->next)
        if (t->id == id) return t;
    return nullptr;
}
void ubahToko(const string& id) {
    Toko* t = cariToko(id);
    if (!t) {
        cout << "Toko tidak ditemukan.\n";
        return;
    }
    t->nama = bacaBaris("Nama baru   : ");
    t->kota = bacaBaris("Kota baru   : ");
    t->rating = bacaFloat("Rating baru : ");
    cout << "Toko diperbarui.\n";
}
void hapusToko(const string& id) {
    Toko* prev = nullptr;
    Toko* t = headToko;
    while (t && t->id != id) {
        prev = t;
        t = t->next;
    }
    if (!t) {
        cout << "Toko tidak ditemukan.\n";
        return;
    }
    // hapus semua produknya (BST dulu, baru delete node list)
    Produk* p = t->child;
    while (p) {
        Produk* next = p->next;
        root = deleteBST(root, p);
        delete p;
        p = next;
    }
    if (prev) prev->next = t->next;
    else headToko = t->next;
    delete t;
    cout << "Toko beserta seluruh produknya dihapus.\n";
}

// ---- Produk (Child) ----
void tambahProduk(const string& idToko, const string& kode, const string& nama,
                  const string& kategori, int harga, int stok) {
    // TODO: sambung ke child toko, lalu root = insertBST(root, produkBaru, toko);
}
void tampilProduk(const string& idToko) {
    // TODO
}
Produk* cariProduk(const string& idToko, const string& kode) {
    // TODO
    return nullptr;
}
void ubahProduk(const string& idToko, const string& kode) {
    // TODO: jika harga diubah, BST harus diperbarui (deleteBST lalu insertBST)
}
void hapusProduk(const string& idToko, const string& kode) {
    // TODO: root = deleteBST(root, produk) DULU, baru lepas dari list & delete
}

// ---- Menu ----
void menuKelolaData() {
    // TODO: submenu CRUD toko & produk
}

// ============================================================================
//                         FADHIL : BINARY SEARCH TREE
// ============================================================================
NodeBST* insertBST(NodeBST* r, Produk* p, Toko* t) {
    // TODO: kunci (harga, kode), return root baru
    return r;
}
NodeBST* deleteBST(NodeBST* r, Produk* p) {
    // TODO: 3 kasus (0, 1, 2 anak), return root baru
    return r;
}
void cariRentang(NodeBST* r, int lo, int hi) {
    // TODO: in-order dengan pruning, pakai cetakProduk
}
void tampilTermurah() {
    // TODO: node paling kiri
}
void tampilTermahal() {
    // TODO: node paling kanan
}

// ============================================================================
//                    VENDRA : BUSINESS LOGIC & INTEGRASI
// ============================================================================
long long hitungNilaiStok(const Toko* t) {
    // TODO
    return 0;
}
void tokoNilaiStokTertinggi() {
    // TODO
}
void hapusStokNol(const string& idToko) {
    // TODO: tiap produk stok 0 -> deleteBST dulu, lalu lepas dari child list
}
