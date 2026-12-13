// ============================================================================
// marketplace.cpp - Implementasi fungsi
//  Dzaky  : Multi Linked List (CRUD toko & produk)
//  Fadhil : Binary Search Tree
//  Vendra : Business Logic & Integrasi
// ============================================================================
#include <iostream>
#include <sstream>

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

string bacaBaris(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin >> ws, s);
    return s;
}

template <typename T>
static T bacaAngka(const string& prompt) {
    while (true) {
        string baris = bacaBaris(prompt);
        if (baris.empty() && cin.eof()) return 0;
        istringstream ss(baris);
        T x;
        char sisa;
        if (ss >> x && !(ss >> sisa)) return x;
        cout << "Input harus angka (desimal pakai titik).\n";
    }
}
 
int bacaInt(const string& prompt) { return bacaAngka<int>(prompt); }
float bacaFloat(const string& prompt) { return bacaAngka<float>(prompt); }
 
void lepasProduk(Toko* t, Produk* p) {
    if (!t || !p) return;
    if (t->child == p) {
        t->child = p->next;
    } else {
        Produk* prev = t->child;
        while (prev && prev->next != p) prev = prev->next;
        if (!prev) return;
        prev->next = p->next;
    }
    p->next = nullptr;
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
    Toko* t = cariToko(idToko);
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
static int bandingKey(const Produk* a, const Produk* b) {
    if (a->harga != b->harga) return a->harga < b->harga ? -1 : 1;
    if (a->kode != b->kode) return a->kode < b->kode ? -1 : 1;
    if (a == b) return 0;
    return less<const Produk*>()(a, b) ? -1 : 1;
}

NodeBST* insertBST(NodeBST* r, Produk* p, Toko* t) {
    if (!r) return new NodeBST{p, t, nullptr, nullptr};
    if (bandingKey(p, r->produk) < 0) r->left = insertBST(r->left, p, t);
    else r->right = insertBST(r->right, p, t);
    return r;
}

NodeBST* deleteBST(NodeBST* r, Produk* p) {
    if (!r) return nullptr;
    int c = bandingKey(p, r->produk);
    if (c < 0) {
        r->left = deleteBST(r->left, p);
    } else if (c > 0) {
        r->right = deleteBST(r->right, p);
    } else {
        if (!r->left) {  // 0 atau 1 anak (kanan)
            NodeBST* tmp = r->right;
            delete r;
            return tmp;
        }
        if (!r->right) {  // 1 anak (kiri)
            NodeBST* tmp = r->left;
            delete r;
            return tmp;
        }
        // 2 anak: ganti dengan successor (paling kiri di subtree kanan)
        NodeBST* s = r->right;
        while (s->left) s = s->left;
        r->produk = s->produk;
        r->toko = s->toko;
        r->right = deleteBST(r->right, s->produk);
    }
    return r;
}

void cariRentang(NodeBST* r, int lo, int hi) {
    if (!r) return;
    if (r->produk->harga >= lo) cariRentang(r->left, lo, hi);
    if (r->produk->harga >= lo && r->produk->harga <= hi)
        cetakProduk(r->produk, r->toko);
    if (r->produk->harga <= hi) cariRentang(r->right, lo, hi);
}

void tampilTermurah() {
    if (!root) {
        cout << "Belum ada produk.\n";
        return;
    }
    NodeBST* n = root;
    while (n->left) n = n->left;
    cetakProduk(n->produk, n->toko);
}

void tampilTermahal() {
    if (!root) {
        cout << "Belum ada produk.\n";
        return;
    }
    NodeBST* n = root;
    while (n->right) n = n->right;
    cetakProduk(n->produk, n->toko);
}

// Cari semua produk dengan harga tepat 'harga' (bisa lebih dari satu).
static int cariHargaRek(NodeBST* r, int harga) {
    if (!r) return 0;
    int n = 0;
    if (r->produk->harga >= harga) n += cariHargaRek(r->left, harga);
    if (r->produk->harga == harga) {
        cetakProduk(r->produk, r->toko);
        n++;
    }
    if (r->produk->harga <= harga) n += cariHargaRek(r->right, harga);
    return n;
}

void cariBST(int harga) {
    int n = cariHargaRek(root, harga);
    if (n == 0) cout << "Tidak ada produk dengan harga tersebut.\n";
    else cout << n << " produk ditemukan.\n";
}

// Traversal in-order: harga naik (harga sama diurutkan kode).
void inOrder(NodeBST* r) {
    if (!r) return;
    inOrder(r->left);
    cetakProduk(r->produk, r->toko);
    inOrder(r->right);
}

// ============================================================================
//                    VENDRA : BUSINESS LOGIC & INTEGRASI
// ============================================================================
long long hitungNilaiStok(const Toko* t) {
    if (!t) return 0;
    long long total = 0;
    for (const Produk* p = t->child; p; p = p->next)
        total += static_cast<long long>(p->harga) * p->stok;   // cegah overflow int
    return total;
}
 
void tokoNilaiStokTertinggi() {
    if (!headToko) {
        cout << "Belum ada toko.\n";
        return;
    }
    long long maks = hitungNilaiStok(headToko);
    for (Toko* t = headToko->next; t; t = t->next) {
        long long nilai = hitungNilaiStok(t);
        if (nilai > maks) maks = nilai;
    }
    // tampilkan semua toko yang nilainya sama dengan maksimum (kalau seri)
    cout << "Toko dengan nilai stok tertinggi:\n";
    for (Toko* t = headToko; t; t = t->next)
        if (hitungNilaiStok(t) == maks)
            cout << "[" << t->id << "] " << t->nama << " (" << t->kota
                 << ") | nilai stok Rp" << maks << "\n";
}
 
void hapusStokNol(const string& idToko) {
    Toko* t = cariToko(idToko);
    if (!t) {
        cout << "Toko tidak ditemukan.\n";
        return;
    }
    int jumlah = 0;
    Produk* p = t->child;
    while (p) {
        Produk* berikut = p->next;       // simpan dulu sebelum p dihapus
        if (p->stok == 0) {
            root = deleteBST(root, p);   // BST DULU
            lepasProduk(t, p);
            cout << "Dihapus: [" << p->kode << "] " << p->nama << "\n";
            delete p;
            jumlah++;
        }
        p = berikut;
    }
    if (jumlah == 0) cout << "Tidak ada produk dengan stok 0.\n";
    else cout << jumlah << " produk stok 0 dihapus.\n";
}

// Hitung berapa toko yang menjual produk dengan kode tertentu.
int hitungParentDariChild(const string& kode) {
    int n = 0;
    for (Toko* t = headToko; t; t = t->next) {
        for (Produk* p = t->child; p; p = p->next) {
            if (p->kode == kode) {
                n++;
                break;
            }
        }
    }
    if (n == 0) cout << "Produk " << kode << " tidak dijual di toko mana pun.\n";
    else cout << "Produk " << kode << " dijual oleh " << n << " toko.\n";
    return n;
}
