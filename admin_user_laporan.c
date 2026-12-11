// Bagian Anggota 7: Cari Akun User, Kelola Akun User & Laporan Penjualan

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAKS_USER    100
#define MAKS_RIWAYAT 500
#define KURS_USD     18392.0

struct User {
    char nama[50];
    char username[30];
    char password[30];
    int saldo;
};

struct Riwayat {
    char tanggal[20];
    char username[30];
    char namaUser[50];
    char namaProduk[50];
    int jumlah;
    int total;
};

void tampilkanGarisBatas();
void tampilkanGarisTipis();
void tampilkanHeader(char judul[]);
void cetakRupiah(int angka);
bool bacaBarisAman(char teks[], int ukuran);
int bacaPilihanMenu(int nilaiKeluar);
bool teksKosong(char teks[]);
bool cekTeksMengandungSpasi(char teks[]);
bool mengandungTeks(char teks[], char kunci[]);
int bacaUser(struct User daftarUser[]);
void simpanUser(struct User daftarUser[], int jumlahUser);
int bacaRiwayat(struct Riwayat riwayat[]);
int cariIndeksUserByUsername(struct User daftarUser[], int jumlahUser, char username[]);

// Sequential Search akun user berdasarkan kata kunci username
void cariAkunUserAdmin() {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;

    char kataKunci[30];
    bool ditemukan = false;
    int nomor = 0;
    int i;

    tampilkanHeader("CARI AKUN USER");
    jumlahUser = bacaUser(daftarUser);

    if (jumlahUser == 0) {
        printf("\n[!] Belum ada akun user terdaftar.\n");
        system("pause");
        return;
    }

    printf("Masukkan kata kunci username (tanpa spasi): ");
    if (bacaBarisAman(kataKunci, sizeof(kataKunci)) == false ||
        teksKosong(kataKunci) == true || cekTeksMengandungSpasi(kataKunci) == true) {
        printf("\n[!] Kata kunci tidak valid (maks 29 karakter, tanpa spasi).\n");
        system("pause");
        return;
    }

    printf("\nHasil pencarian \"%s\":\n", kataKunci);
    tampilkanGarisTipis();

    for (i = 0; i < jumlahUser; i++) {
        if (mengandungTeks(daftarUser[i].username, kataKunci) == true) {
            ditemukan = true;
            nomor++;
            printf("  %d. Nama: %s | Username: %s | Saldo: Rp ", nomor, daftarUser[i].nama, daftarUser[i].username);
            cetakRupiah(daftarUser[i].saldo);
            printf("\n");
        }
    }

    if (ditemukan == false) {
        printf("  Tidak ditemukan akun dengan kata kunci \"%s\".\n", kataKunci);
    }
    tampilkanGarisBatas();
    system("pause");
}

void tampilkanSemuaUserAdmin(struct User daftarUser[], int jumlahUser) {
    int i;

    tampilkanHeader("DAFTAR SEMUA AKUN USER");
    if (jumlahUser == 0) {
        printf("\nBelum ada akun user terdaftar.\n");
        system("pause");
        return;
    }

    for (i = 0; i < jumlahUser; i++) {
        printf("  %d. Nama: %s | Username: %s | Saldo: Rp ", i + 1, daftarUser[i].nama, daftarUser[i].username);
        cetakRupiah(daftarUser[i].saldo);
        printf("\n");
    }
    tampilkanGarisBatas();
    system("pause");
}

void hapusAkunUserAdmin(struct User daftarUser[], int *jumlahUser) {
    char username[30];
    int indeks = -1;
    int konfirmasi = 0;
    int i;

    tampilkanHeader("HAPUS AKUN USER");
    if (*jumlahUser == 0) {
        printf("\n[!] Belum ada akun user.\n");
        system("pause");
        return;
    }

    for (i = 0; i < *jumlahUser; i++) {
        printf("  %d. %s (%s) | Saldo: Rp ", i + 1, daftarUser[i].nama, daftarUser[i].username);
        cetakRupiah(daftarUser[i].saldo);
        printf("\n");
    }
    tampilkanGarisTipis();

    printf("Masukkan username yang ingin dihapus: ");
    if (bacaBarisAman(username, sizeof(username)) == false ||
        teksKosong(username) == true || cekTeksMengandungSpasi(username) == true) {
        printf("\n[!] Username tidak valid (maks 29 karakter, tanpa spasi).\n");
        system("pause");
        return;
    }

    indeks = cariIndeksUserByUsername(daftarUser, *jumlahUser, username);
    if (indeks == -1) {
        printf("\n[!] Akun tidak ditemukan.\n");
        system("pause");
        return;
    }

    printf("Yakin menghapus akun %s (%s) dengan saldo Rp ", daftarUser[indeks].nama, daftarUser[indeks].username);
    cetakRupiah(daftarUser[indeks].saldo);
    printf("? (1. Ya / 2. Batal): ");
    scanf("%d", &konfirmasi);
    if (konfirmasi != 1) {
        printf("\nPenghapusan dibatalkan.\n");
        system("pause");
        return;
    }

    for (i = indeks; i < *jumlahUser - 1; i++) {
        daftarUser[i] = daftarUser[i + 1];
    }
    *jumlahUser = *jumlahUser - 1;

    simpanUser(daftarUser, *jumlahUser);
    printf("\nAkun berhasil dihapus dari user.dat.\n");
    system("pause");
}

void kelolaAkunUserAdmin() {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;
    int pilihan = 0;

    do {
        jumlahUser = bacaUser(daftarUser);
        tampilkanHeader("KELOLA AKUN USER");
        printf("  Total Akun Terdaftar : %d akun\n", jumlahUser);
        tampilkanGarisBatas();

        printf("  [1] Lihat Semua Akun User\n");
        printf("  [2] Hapus Akun User\n");
        printf("  [3] Kembali\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-3): ");
        pilihan = bacaPilihanMenu(3);

        if (pilihan == 1) {
            tampilkanSemuaUserAdmin(daftarUser, jumlahUser);
        } else if (pilihan == 2) {
            hapusAkunUserAdmin(daftarUser, &jumlahUser);
        } else if (pilihan != 3) {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihan != 3);
}

void laporanPenjualanAdmin() {
    struct Riwayat riwayat[MAKS_RIWAYAT];
    struct User daftarUser[MAKS_USER];
    int jumlahRiwayat = 0;
    int jumlahUser = 0;

    char namaPembeli[50];
    int indeksUser = -1;
    int totalPendapatan = 0;
    float pendapatanUSD = 0.0;
    int i;

    tampilkanHeader("LAPORAN PENJUALAN & RIWAYAT");
    jumlahRiwayat = bacaRiwayat(riwayat);
    jumlahUser = bacaUser(daftarUser);

    if (jumlahRiwayat == 0) {
        printf("\nBelum ada transaksi tercatat di riwayat.dat.\n");
        system("pause");
        return;
    }

    for (i = 0; i < jumlahRiwayat; i++) {
        indeksUser = cariIndeksUserByUsername(daftarUser, jumlahUser, riwayat[i].username);
        if (indeksUser != -1) {
            strcpy(namaPembeli, daftarUser[indeksUser].nama);
        } else if (strlen(riwayat[i].namaUser) > 0) {
            strcpy(namaPembeli, riwayat[i].namaUser);
        } else {
            strcpy(namaPembeli, riwayat[i].username);
        }

        totalPendapatan = totalPendapatan + riwayat[i].total;
        printf("  %d. Nama User : %s (%s)\n", i + 1, namaPembeli, riwayat[i].username);
        printf("     Tanggal   : %s | Produk: %s (%d pcs) | Total Harga: Rp ",
               riwayat[i].tanggal, riwayat[i].namaProduk, riwayat[i].jumlah);
        cetakRupiah(riwayat[i].total);
        printf("\n");
        tampilkanGarisTipis();
    }

    pendapatanUSD = (float)totalPendapatan / KURS_USD;
    printf("  Total Transaksi Tercatat         : %d item\n", jumlahRiwayat);
    printf("  Total Pendapatan Vending Machine : Rp ");
    cetakRupiah(totalPendapatan);
    printf(" ($ %f)\n", pendapatanUSD);
    tampilkanGarisBatas();
    system("pause");
}
