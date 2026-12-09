// Anggota 1: Menu Utama, Inisialisasi & Utilitas File Binary

#include <stdio.h>
#include <string.h>
#include "dvends.h"

void tampilkanHeader(char judul[]) {
    printf("\n==================================================\n");
    printf("            DVends - VENDING MACHINE\n");
    printf("--------------------------------------------------\n");
    printf("  %s\n", judul);
    printf("==================================================\n");
}

void inisialisasiProdukDefault() {
    FILE *fp = fopen(FILE_PRODUK, "rb");
    if (fp != NULL) {
        fclose(fp);
        return;
    }

    Produk awal[6] = {
        {101, "Air Mineral 600ml", "Minuman", 5000,  20},
        {102, "Teh Botol Dingin",  "Minuman", 7000,  15},
        {103, "Kopi Kaleng Latte", "Minuman", 12000, 12},
        {104, "Keripik Kentang",   "Snack",   10000, 18},
        {105, "Cokelat Batang",    "Snack",   15000, 10},
        {106, "Biskuit Krim",      "Snack",   8500,  14}
    };

    simpanSemuaProduk(awal, 6);
}

int bacaSemuaUser(User daftar[]) {
    FILE *fp = fopen(FILE_USERS, "rb");
    int jumlah = 0;

    if (fp == NULL) {
        return 0;
    }

    while (jumlah < MAX_USERS && fread(&daftar[jumlah], sizeof(User), 1, fp) == 1) {
        jumlah++;
    }

    fclose(fp);
    return jumlah;
}

void simpanSemuaUser(User daftar[], int jumlah) {
    FILE *fp = fopen(FILE_USERS, "wb");
    if (fp == NULL) {
        printf("Gagal membuka file %s\n", FILE_USERS);
        return;
    }

    if (jumlah > 0) {
        fwrite(daftar, sizeof(User), jumlah, fp);
    }
    fclose(fp);
}

int bacaSemuaProduk(Produk daftar[]) {
    FILE *fp = fopen(FILE_PRODUK, "rb");
    int jumlah = 0;

    if (fp == NULL) {
        return 0;
    }

    while (jumlah < MAX_PRODUK && fread(&daftar[jumlah], sizeof(Produk), 1, fp) == 1) {
        jumlah++;
    }

    fclose(fp);
    return jumlah;
}

void simpanSemuaProduk(Produk daftar[], int jumlah) {
    FILE *fp = fopen(FILE_PRODUK, "wb");
    if (fp == NULL) {
        printf("Gagal membuka file %s\n", FILE_PRODUK);
        return;
    }

    if (jumlah > 0) {
        fwrite(daftar, sizeof(Produk), jumlah, fp);
    }
    fclose(fp);
}

int bacaSemuaRiwayat(Riwayat daftar[]) {
    FILE *fp = fopen(FILE_RIWAYAT, "rb");
    int jumlah = 0;

    if (fp == NULL) {
        return 0;
    }

    while (jumlah < MAX_RIWAYAT && fread(&daftar[jumlah], sizeof(Riwayat), 1, fp) == 1) {
        jumlah++;
    }

    fclose(fp);
    return jumlah;
}

int bacaKeranjang(ItemKeranjang keranjang[]) {
    FILE *fp = fopen(FILE_KERANJANG, "rb");
    int jumlah = 0;

    if (fp == NULL) {
        return 0;
    }

    while (jumlah < MAX_KERANJANG && fread(&keranjang[jumlah], sizeof(ItemKeranjang), 1, fp) == 1) {
        jumlah++;
    }

    fclose(fp);
    return jumlah;
}

void simpanKeranjang(ItemKeranjang keranjang[], int jumlah) {
    FILE *fp = fopen(FILE_KERANJANG, "wb");
    if (fp == NULL) {
        printf("Gagal membuka file %s\n", FILE_KERANJANG);
        return;
    }

    if (jumlah > 0) {
        fwrite(keranjang, sizeof(ItemKeranjang), jumlah, fp);
    }
    fclose(fp);
}

int main() {
    int pilihan;

    inisialisasiProdukDefault();

    do {
        tampilkanHeader("MENU UTAMA");
        printf("1. Registrasi User\n");
        printf("2. Login User\n");
        printf("3. Login Admin\n");
        printf("4. Keluar Program\n");
        printf("--------------------------------------------------\n");
        pilihan = -1;
        printf("Masukkan pilihan: ");
        scanf("%d", &pilihan);
        while (getchar() != '\n');

        switch (pilihan) {
            case 1:
                registrasiUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                loginAdmin();
                break;
            case 4:
                printf("\nKeluar program. Terima kasih!\n");
                break;
            default:
                printf("\nPilihan tidak valid!\n");
                break;
        }
    } while (pilihan != 4);

    return 0;
}
