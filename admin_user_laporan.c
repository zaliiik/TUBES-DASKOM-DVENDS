// Anggota 7: Manajemen Akun User & Laporan Penjualan Admin

#include <stdio.h>
#include <string.h>
#include "dvends.h"

void kelolaAkunUserAdmin() {
    User daftarUser[MAX_USERS];
    int jumlahUser = bacaSemuaUser(daftarUser);
    char pilihan, konfirmasi;
    char usernameHapus[30];
    int i, idx;

    tampilkanHeader("KELOLA AKUN USER");

    if (jumlahUser == 0) {
        printf("Belum ada akun user.\n");
        return;
    }

    while (1) {
        if (jumlahUser == 0) {
            printf("\nBelum ada akun user.\n");
            return;
        }

        printf("\nDaftar Akun User:\n");
        for (i = 0; i < jumlahUser; i++) {
            printf("%d. Nama: %-18s | Username: %-12s | Saldo: Rp %d\n",
                   i + 1, daftarUser[i].nama, daftarUser[i].username, daftarUser[i].saldo);
        }

        printf("\nApakah ingin menghapus akun? (y/n): ");
        scanf(" %c", &pilihan);

        if (pilihan != 'y' && pilihan != 'Y') {
            return;
        }

        printf("Masukkan username yang akan dihapus: ");
        scanf(" %[^\n]", usernameHapus);

        idx = -1;
        for (i = 0; i < jumlahUser; i++) {
            if (strcmp(daftarUser[i].username, usernameHapus) == 0) {
                idx = i;
                break;
            }
        }

        if (idx == -1) {
            printf("\nAkun tidak ditemukan!\n");
            continue;
        }

        printf("Konfirmasi hapus akun '%s'? (y/n): ", daftarUser[idx].username);
        scanf(" %c", &konfirmasi);

        if (konfirmasi != 'y' && konfirmasi != 'Y') {
            printf("\nPenghapusan dibatalkan.\n");
            continue;
        }

        for (i = idx; i < jumlahUser - 1; i++) {
            daftarUser[i] = daftarUser[i + 1];
        }
        jumlahUser--;

        simpanSemuaUser(daftarUser, jumlahUser);
        printf("\nAkun berhasil dihapus!\n");
    }
}

void cariAkunUserAdmin() {
    User daftarUser[MAX_USERS];
    int jumlahUser = bacaSemuaUser(daftarUser);
    char kataKunci[30];
    int i, ditemukan = 0;

    tampilkanHeader("CARI AKUN USER");

    if (jumlahUser == 0) {
        printf("Belum ada akun user.\n");
        return;
    }

    printf("Masukkan kata kunci username: ");
    scanf(" %[^\n]", kataKunci);

    printf("\nHasil Pencarian:\n");
    for (i = 0; i < jumlahUser; i++) {
        if (strstr(daftarUser[i].username, kataKunci) != NULL) {
            printf("Nama: %-18s | Username: %-12s | Saldo: Rp %d\n",
                   daftarUser[i].nama, daftarUser[i].username, daftarUser[i].saldo);
            ditemukan = 1;
        }
    }

    if (ditemukan == 0) {
        printf("Akun tidak ditemukan.\n");
    }
}

void laporanPenjualanAdmin() {
    Riwayat daftarRiwayat[MAX_RIWAYAT];
    int jumlahRiwayat = bacaSemuaRiwayat(daftarRiwayat);
    int totalPendapatan = 0;
    int i;

    tampilkanHeader("LAPORAN PENJUALAN & RIWAYAT");

    if (jumlahRiwayat == 0) {
        printf("Belum ada riwayat penjualan.\n");
        printf("Total Pendapatan Vending Machine: Rp 0\n");
        return;
    }

    for (i = 0; i < jumlahRiwayat; i++) {
        printf("%d. [%s] User: %-10s | Produk: %-20s | Total: Rp %d\n",
               i + 1,
               daftarRiwayat[i].tanggal,
               daftarRiwayat[i].username,
               daftarRiwayat[i].detailProduk,
               daftarRiwayat[i].totalHarga);
        totalPendapatan = totalPendapatan + daftarRiwayat[i].totalHarga;
    }

    printf("--------------------------------------------------\n");
    printf("Total Pendapatan Vending Machine: Rp %d\n", totalPendapatan);
}
