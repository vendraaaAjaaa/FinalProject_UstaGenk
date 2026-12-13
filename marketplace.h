// ============================================================================
// marketplace.h - Struktur data & deklarasi fungsi
// Final Project Struktur Data - Topik 2: Marketplace Toko dan Produk (MLL-00)
//
// PEMBAGIAN TUGAS
//  Dzaky  : Multi Linked List (struct Toko/Produk + CRUD toko & produk + menu kelola data)
//  Fadhil : Binary Search Tree (indeks harga, insert/delete, range search, termurah/termahal)
//  Vendra : Business Logic & Integrasi (fitur khusus, integrasi MLL-BST, menu utama, pengujian)
//
// ATURAN BERSAMA (jangan diubah tanpa diskusi):
//  1. BST menyimpan POINTER ke Produk (bukan salinan), jadi stok selalu sinkron.
//  2. Urutan BST: harga lebih kecil -> kiri; harga sama dibedakan oleh kode
//     (agar produk berharga sama dari toko mana pun tidak hilang).
//  3. Setiap produk baru WAJIB masuk ke child list DAN ke BST.
//  4. Hapus produk: hapus dari BST DULU, baru dari child list lalu delete.
// ============================================================================
#ifndef MARKETPLACE_H
#define MARKETPLACE_H

#include <string>

// ============================== STRUKTUR DATA ===============================
struct Produk {                 // CHILD  (milik Dzaky)
    std::string kode, nama, kategori;
    int harga, stok;
    Produk* next;
};

struct Toko {                   // PARENT (milik Dzaky)
    std::string id, nama, kota;
    float rating;
    Produk* child;              // head list produk milik toko ini
    Toko* next;
};

struct NodeBST {                // NODE BST (milik Fadhil)
    Produk* produk;             // pointer ke produk di child list
    Toko* toko;                 // pemilik produk (untuk ditampilkan saat pencarian)
    NodeBST *left, *right;
};

extern Toko* headToko;          // head list parent
extern NodeBST* root;           // root BST harga

// ============================ HELPER BERSAMA ================================
void cetakProduk(const Produk* p, const Toko* t);
std::string bacaBaris(const std::string& prompt);
int bacaInt(const std::string& prompt);
int bacaInt(const std::string& prompt, int min, int max);
float bacaFloat(const std::string& prompt);
void lepasProduk(Toko* t, Produk* p);  // hapus dari child list (tanpa delete)

// ============================ DZAKY : MLL (CRUD) ============================
// Toko
void tambahToko(const std::string& id, const std::string& nama,
                const std::string& kota, float rating);
void tampilSemuaToko();                                  // toko + seluruh produknya
Toko* cariToko(const std::string& id);
void ubahToko(const std::string& id);
void hapusToko(const std::string& id);                   // hapus juga seluruh produknya (+ dari BST)
// Produk (pada toko tertentu)
void tambahProduk(const std::string& idToko, const std::string& kode,
                  const std::string& nama, const std::string& kategori,
                  int harga, int stok);                  // juga insert ke BST
void tampilProduk(const std::string& idToko);
Produk* cariProduk(const std::string& idToko, const std::string& kode);
void ubahProduk(const std::string& idToko, const std::string& kode);
void hapusProduk(const std::string& idToko, const std::string& kode);  // juga hapus dari BST
// Menu
void menuKelolaData();                                   // menu CRUD toko & produk

// ============================ FADHIL : BST ==================================
NodeBST* insertBST(NodeBST* r, Produk* p, Toko* t);
NodeBST* deleteBST(NodeBST* r, Produk* p);
void cariRentang(NodeBST* r, int lo, int hi);            // range search
void tampilTermurah();
void tampilTermahal();
void cariBST(int harga);                                 // cari harga tepat
void inOrder(NodeBST* r);                               // traversal harga naik

// ============================ VENDRA : BUSINESS LOGIC =======================
long long hitungNilaiStok(const Toko* t);                // sum(harga x stok)
void tokoNilaiStokTertinggi();
void hapusStokNol(const std::string& idToko);            // hapus dari MLL + BST
int hitungParentDariChild(const std::string& kode);      // jumlah toko yang menjual produk

#endif
