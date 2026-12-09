#ifndef DVENDS_H
#define DVENDS_H

#include <stdio.h>
#include <string.h>

#define FILE_USERS     "users.bin"
#define FILE_PRODUK    "produk.bin"
#define FILE_RIWAYAT   "riwayat.bin"
#define FILE_KERANJANG "keranjang.bin"
#define FILE_TEMP      "temp.bin"

#define MAX_USERS      100
#define MAX_PRODUK     100
#define MAX_KERANJANG  50
#define MAX_RIWAYAT    200

#define ADMIN_USER     "admin"
#define ADMIN_PASS     "admin123"

#define KURS_USD       18392.0

typedef struct {
    char nama[50];
    char username[30];
    char password[30];
    int saldo;
} User;

typedef struct {
    int id;
    char nama[50];
    char kategori[30];
    int harga;
    int stok;
} Produk;

typedef struct {
    int idProduk;
    char namaProduk[50];
    int harga;
    int jumlah;
} ItemKeranjang;

typedef struct {
    char tanggal[20];
    char username[30];
    char detailProduk[200];
    int totalHarga;
} Riwayat;

// Anggota 1: main.c
void tampilkanHeader(char judul[]);
void inisialisasiProdukDefault();
int bacaSemuaUser(User daftar[]);
void simpanSemuaUser(User daftar[], int jumlah);
int bacaSemuaProduk(Produk daftar[]);
void simpanSemuaProduk(Produk daftar[], int jumlah);
int bacaSemuaRiwayat(Riwayat daftar[]);
int bacaKeranjang(ItemKeranjang keranjang[]);
void simpanKeranjang(ItemKeranjang keranjang[], int jumlah);

// Anggota 2: auth.c
void urutkanUserByUsername(User daftar[], int jumlah);
int cekUsernameBinarySearch(User daftar[], int jumlah, char username[]);
void registrasiUser();
void loginUser();
void loginAdmin();

// Anggota 3: user_akun.c
void menuUser(char usernameLogin[]);
void kelolaAkunUser(char usernameLogin[]);
void lihatProfilUser(char usernameLogin[]);
void ubahUsernameUser(char usernameLogin[]);
void ubahPasswordUser(char usernameLogin[]);
void topUpSaldoUser(char usernameLogin[]);

// Anggota 4: user_produk_keranjang.c
void urutkanProdukByNama(Produk daftar[], int jumlah);
int hitungTotalKeranjang(ItemKeranjang keranjang[], int jumlah);
void lihatDanCariProduk();
void menuKeranjangBelanja();
void tambahItemKeKeranjang();
void ubahJumlahItemKeranjang();
void hapusItemDariKeranjang();

// Anggota 5: user_transaksi.c
void checkoutPembelian(char usernameLogin[], int *totalTerakhir);
void konversiMataUang(int totalTerakhir);
void riwayatPembelianUser(char usernameLogin[]);

// Anggota 6: admin_produk.c
void menuAdmin();
void kelolaProdukAdmin();
void tambahProdukAdmin();
void editProdukAdmin();
void hapusProdukAdmin();
void kelolaStokAdmin();
void pengelolaanDataProdukAdmin();
void urutkanProdukByID(Produk daftar[], int jumlah);
void urutkanProdukByHarga(Produk daftar[], int jumlah);
void urutkanProdukByStok(Produk daftar[], int jumlah);

// Anggota 7: admin_user_laporan.c
void kelolaAkunUserAdmin();
void cariAkunUserAdmin();
void laporanPenjualanAdmin();

#endif
