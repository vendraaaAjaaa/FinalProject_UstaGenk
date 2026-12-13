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
    Toko* t = cariToko(idToko);
    if (!t) {
        cout << "Toko tidak ditemukan.\n";
        return;
    }
    if (cariProduk(idToko, kode)) {
        cout << "Kode produk '" << kode << "' sudah ada di toko ini.\n";
        return;
    }
    Produk* baru = new Produk{kode, nama, kategori, harga, stok, nullptr};
    if (!t->child) {
        t->child = baru;
    } else {
        Produk* p = t->child;
        while (p->next) p = p->next;
        p->next = baru;
    }
    root = insertBST(root, baru, t);
    cout << "Produk '" << nama << "' ditambahkan.\n";
}
void tampilProduk(const string& idToko) {
    Toko* t = cariToko(idToko);
    if (!t) {
        cout << "Toko tidak ditemukan.\n";
        return;
    }
    if (!t->child) {
        cout << "Toko belum punya produk.\n";
        return;
    }
    for (Produk* p = t->child; p; p = p->next) cetakProduk(p, t);
}
Produk* cariProduk(const string& idToko, const string& kode) {
    oko* t = cariToko(idToko);
    if (!t) return nullptr;
    for (Produk* p = t->child; p; p = p->next)
        if (p->kode == kode) return p;
    return nullptr;
}
void ubahProduk(const string& idToko, const string& kode) {
    Toko* t = cariToko(idToko);
    Produk* p = cariProduk(idToko, kode);
    if (!t || !p) {
        cout << "Toko atau produk tidak ditemukan.\n";
        return;
    }
    // keluarkan dari BST dulu karena kunci (harga) bisa berubah
    root = deleteBST(root, p);
    p->nama = bacaBaris("Nama baru     : ");
    p->kategori = bacaBaris("Kategori baru : ");
    p->harga = bacaInt("Harga baru    : ");
    p->stok = bacaInt("Stok baru     : ");
    root = insertBST(root, p, t);
    cout << "Produk diperbarui.\n";
}
void hapusProduk(const string& idToko, const string& kode) {
    Toko* t = cariToko(idToko);
    Produk* p = cariProduk(idToko, kode);
    if (!t || !p) {
        cout << "Toko atau produk tidak ditemukan.\n";
        return;
    }
    root = deleteBST(root, p);  // BST DULU
    lepasProduk(t, p);
    delete p;
    cout << "Produk dihapus.\n";
}

// ---- Menu ----
void menuKelolaData() {
    int pilih;
    do {
        cout << "\n=== KELOLA DATA ===\n"
             << "1. Tambah toko\n"
             << "2. Tampil semua toko\n"
             << "3. Ubah toko\n"
             << "4. Hapus toko\n"
             << "5. Tambah produk\n"
             << "6. Tampil produk toko\n"
             << "7. Ubah produk\n"
             << "8. Hapus produk\n"
             << "0. Kembali\n";
        pilih = bacaInt("Pilih: ");
        switch (pilih) {
            case 1: {
                string id = bacaBaris("ID toko : ");
                string nama = bacaBaris("Nama    : ");
                string kota = bacaBaris("Kota    : ");
                float rating = bacaFloat("Rating  : ");
                tambahToko(id, nama, kota, rating);
                break;
            }
            case 2:
                tampilSemuaToko();
                break;
            case 3:
                ubahToko(bacaBaris("ID toko : "));
                break;
            case 4:
                hapusToko(bacaBaris("ID toko : "));
                break;
            case 5: {
                string id = bacaBaris("ID toko  : ");
                string kode = bacaBaris("Kode     : ");
                string nama = bacaBaris("Nama     : ");
                string kat = bacaBaris("Kategori : ");
                int harga = bacaInt("Harga    : ");
                int stok = bacaInt("Stok     : ");
                tambahProduk(id, kode, nama, kat, harga, stok);
                break;
            }
            case 6:
                tampilProduk(bacaBaris("ID toko : "));
                break;
            case 7: {
                string id = bacaBaris("ID toko : ");
                string kode = bacaBaris("Kode    : ");
                ubahProduk(id, kode);
                break;
            }
            case 8: {
                string id = bacaBaris("ID toko : ");
                string kode = bacaBaris("Kode    : ");
                hapusProduk(id, kode);
                break;
            }
            case 0:
                break;
            default:
                cout << "Pilihan tidak valid.\n";
        }
    } while (pilih != 0 && !cin.eof());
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
