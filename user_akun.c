// Bagian Anggota 3: Menu Belanja User & Kelola Akun

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAKS_USER      100
#define MAKS_KERANJANG 10
#define MAKS_SALDO     100000000
#define KURS_USD       18392.0

struct User {
    char nama[50];
    char username[30];
    char password[30];
    int saldo;
};

struct Keranjang {
    int idProduk;
    int indeks;
    int jumlah;
};

void tampilkanGarisBatas();
void tampilkanGarisTipis();
void tampilkanHeader(char judul[]);
void cetakRupiah(int angka);
bool bacaBarisAman(char teks[], int ukuran);
int bacaPilihanMenu(int nilaiKeluar);
bool teksKosong(char teks[]);
bool cekTeksMengandungSpasi(char teks[]);
int bacaUser(struct User daftarUser[]);
void simpanUser(struct User daftarUser[], int jumlahUser);
int cariIndeksUserByUsername(struct User daftarUser[], int jumlahUser, char username[]);

void lihatDanCariProduk();
void menuKeranjangBelanja(struct Keranjang keranjang[], int *jumlahKeranjang, int *totalSementara);
void checkoutPembelian(char username[], struct Keranjang keranjang[], int *jumlahKeranjang, int *totalSementara, int *totalTerakhir);
void konversiMataUang(struct Keranjang keranjang[], int jumlahKeranjang, int totalTerakhir);
void riwayatPembelianUser(char username[]);

void lihatDetailAkunUser(char username[]) {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;
    int indeks = -1;
    float saldoUSD = 0.0;

    tampilkanHeader("DETAIL AKUN PEMBELI");
    jumlahUser = bacaUser(daftarUser);
    indeks = cariIndeksUserByUsername(daftarUser, jumlahUser, username);

    if (indeks == -1) {
        printf("\n[!] Akun tidak ditemukan di file user.dat.\n");
        system("pause");
        return;
    }

    saldoUSD = (float)daftarUser[indeks].saldo / KURS_USD;
    printf("Nama Lengkap : %s\n", daftarUser[indeks].nama);
    printf("Username     : %s\n", daftarUser[indeks].username);
    printf("Saldo Akun   : Rp ");
    cetakRupiah(daftarUser[indeks].saldo);
    printf(" ($ %f)\n", saldoUSD);
    tampilkanGarisBatas();
    system("pause");
}

void lihatSaldoUser(char username[]) {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;
    int indeks = -1;
    float saldoUSD = 0.0;

    tampilkanHeader("SALDO AKUN PEMBELI");
    jumlahUser = bacaUser(daftarUser);
    indeks = cariIndeksUserByUsername(daftarUser, jumlahUser, username);

    if (indeks == -1) {
        printf("\n[!] Akun tidak ditemukan.\n");
        system("pause");
        return;
    }

    saldoUSD = (float)daftarUser[indeks].saldo / KURS_USD;
    printf("Pemilik Akun : %s\n", daftarUser[indeks].nama);
    printf("Saldo Rupiah : Rp ");
    cetakRupiah(daftarUser[indeks].saldo);
    printf("\n");
    printf("Estimasi USD : $ %f\n", saldoUSD);
    printf("Kurs Patokan : 1 USD = Rp ");
    cetakRupiah((int)KURS_USD);
    printf("\n");
    tampilkanGarisBatas();
    system("pause");
}

void ubahPasswordUser(char username[]) {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;
    int indeks = -1;

    char passwordLama[30];
    char passwordBaru[30];
    char konf_password[30];

    tampilkanHeader("UBAH PASSWORD AKUN");
    jumlahUser = bacaUser(daftarUser);
    indeks = cariIndeksUserByUsername(daftarUser, jumlahUser, username);

    if (indeks == -1) {
        printf("\n[!] Akun tidak ditemukan.\n");
        system("pause");
        return;
    }

    printf("Masukkan password lama : ");
    if (bacaBarisAman(passwordLama, sizeof(passwordLama)) == false ||
        teksKosong(passwordLama) == true || cekTeksMengandungSpasi(passwordLama) == true) {
        printf("\n[!] Input password tidak valid (maks 29 karakter, tanpa spasi).\n");
        system("pause");
        return;
    }

    if (strcmp(daftarUser[indeks].password, passwordLama) != 0) {
        printf("\n[!] Password lama salah. Password tidak diubah.\n");
        system("pause");
        return;
    }

    printf("Masukkan password baru (tanpa spasi): ");
    if (bacaBarisAman(passwordBaru, sizeof(passwordBaru)) == false ||
        teksKosong(passwordBaru) == true || cekTeksMengandungSpasi(passwordBaru) == true) {
        printf("\n[!] Password baru tidak valid (maks 29 karakter, tanpa spasi).\n");
        system("pause");
        return;
    }

    printf("Ulangi password baru                : ");
    if (bacaBarisAman(konf_password, sizeof(konf_password)) == false ||
        teksKosong(konf_password) == true || cekTeksMengandungSpasi(konf_password) == true) {
        printf("\n[!] Konfirmasi password tidak valid (maks 29 karakter, tanpa spasi).\n");
        system("pause");
        return;
    }

    if (strcmp(passwordBaru, konf_password) != 0) {
        printf("\n[!] Konfirmasi password tidak sama.\n");
        system("pause");
        return;
    }

    strcpy(daftarUser[indeks].password, passwordBaru);
    simpanUser(daftarUser, jumlahUser);
    printf("\nPassword berhasil diperbarui dan disimpan ke user.dat.\n");
    system("pause");
}

void topUpSaldoUser(char username[]) {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;
    int indeks = -1;

    int pilihanNominal = 0;
    int nominal = 0;
    int saldo = 0;
    int konfirmasi = 0;

    tampilkanHeader("TOP-UP SALDO AKUN");
    jumlahUser = bacaUser(daftarUser);
    indeks = cariIndeksUserByUsername(daftarUser, jumlahUser, username);

    if (indeks == -1) {
        printf("\n[!] Akun tidak ditemukan.\n");
        system("pause");
        return;
    }

    saldo = daftarUser[indeks].saldo;
    printf("Saldo saat ini : Rp ");
    cetakRupiah(saldo);
    printf("\n\nPILIH NOMINAL TOP-UP:\n");
    printf("  [1] Paket Rp 10.000\n");
    printf("  [2] Paket Rp 20.000\n");
    printf("  [3] Paket Rp 50.000\n");
    printf("  [4] Paket Rp 100.000\n");
    printf("  [5] Input Nominal Manual\n");
    printf("  [6] Batal\n");
    printf("Pilih paket (1-6): ");
    scanf("%d", &pilihanNominal);

    if (pilihanNominal == 1) {
        nominal = 10000;
    } else if (pilihanNominal == 2) {
        nominal = 20000;
    } else if (pilihanNominal == 3) {
        nominal = 50000;
    } else if (pilihanNominal == 4) {
        nominal = 100000;
    } else if (pilihanNominal == 5) {
        printf("Masukkan nominal top-up (Rp): ");
        scanf("%d", &nominal);
    } else {
        printf("\nTop-up dibatalkan.\n");
        system("pause");
        return;
    }

    if (nominal <= 0 || nominal > MAKS_SALDO || saldo > MAKS_SALDO - nominal) {
        printf("\n[!] Nominal tidak valid atau melebihi batas saldo (Rp 100.000.000).\n");
        system("pause");
        return;
    }

    printf("\nTambah saldo sebesar Rp ");
    cetakRupiah(nominal);
    printf("? (1. Ya / 2. Batal): ");
    scanf("%d", &konfirmasi);
    if (konfirmasi != 1) {
        printf("\nTop-up dibatalkan.\n");
        system("pause");
        return;
    }

    saldo = saldo + nominal;
    daftarUser[indeks].saldo = saldo;
    simpanUser(daftarUser, jumlahUser);
    printf("\nTop-up berhasil! Saldo terbaru: Rp ");
    cetakRupiah(saldo);
    printf("\n");
    system("pause");
}

void kelolaAkunUser(char username[]) {
    int pilihan_menu = 0;

    // Menu akun user memakai if / else if (tanpa switch-case)
    do {
        tampilkanHeader("KELOLA AKUN USER");
        printf("  Akun : %s\n", username);
        tampilkanGarisBatas();

        printf("\nPILIHAN KELOLA AKUN:\n");
        printf("  [1] Lihat Detail Akun\n");
        printf("  [2] Ubah Password di File\n");
        printf("  [3] Lihat Saldo Akun\n");
        printf("  [4] Top-up Saldo\n");
        printf("  [5] Kembali\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-5): ");
        pilihan_menu = bacaPilihanMenu(5);

        if (pilihan_menu == 1) {
            lihatDetailAkunUser(username);
        } else if (pilihan_menu == 2) {
            ubahPasswordUser(username);
        } else if (pilihan_menu == 3) {
            lihatSaldoUser(username);
        } else if (pilihan_menu == 4) {
            topUpSaldoUser(username);
        } else if (pilihan_menu != 5) {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihan_menu != 5);
}

void menuUser(char username[]) {
    struct Keranjang keranjang[MAKS_KERANJANG];
    int jumlahKeranjang = 0;
    int totalSementara = 0;
    int totalTerakhir = 0;
    int pilihanMenu = 0;

    do {
        tampilkanHeader("MENU PEMBELI (USER)");
        printf("  Akun Aktif : %s | Keranjang : %d item\n", username, jumlahKeranjang);
        tampilkanGarisBatas();

        printf("\nPILIHAN LAYANAN:\n");
        printf("  [1] Kelola Akun (Detail, Password, Saldo, Top-up)\n");
        printf("  [2] Lihat & Cari Produk Katalog\n");
        printf("  [3] Keranjang Belanja\n");
        printf("  [4] Checkout Pembelian\n");
        printf("  [5] Konversi Mata Uang (IDR ke USD)\n");
        printf("  [6] Riwayat Pembelian Saya\n");
        printf("  [7] Logout\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-7): ");
        pilihanMenu = bacaPilihanMenu(7);

        if (pilihanMenu == 1) {
            kelolaAkunUser(username);
        } else if (pilihanMenu == 2) {
            lihatDanCariProduk();
        } else if (pilihanMenu == 3) {
            menuKeranjangBelanja(keranjang, &jumlahKeranjang, &totalSementara);
        } else if (pilihanMenu == 4) {
            checkoutPembelian(username, keranjang, &jumlahKeranjang, &totalSementara, &totalTerakhir);
        } else if (pilihanMenu == 5) {
            konversiMataUang(keranjang, jumlahKeranjang, totalTerakhir);
        } else if (pilihanMenu == 6) {
            riwayatPembelianUser(username);
        } else if (pilihanMenu == 7) {
            printf("\nLogout berhasil. Kembali ke Menu Utama.\n");
            system("pause");
        } else {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihanMenu != 7);
}
