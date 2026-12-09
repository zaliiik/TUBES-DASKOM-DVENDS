// Anggota 6: Menu Admin, Kelola Produk, Stok & Sorting Data

#include <stdio.h>
#include <string.h>
#include "dvends.h"

void urutkanProdukByID(Produk daftar[], int jumlah) {
    int i, j;
    Produk temp;

    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - 1 - i; j++) {
            if (daftar[j].id > daftar[j + 1].id) {
                temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }
}

void urutkanProdukByHarga(Produk daftar[], int jumlah) {
    int i, j;
    Produk temp;

    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - 1 - i; j++) {
            if (daftar[j].harga > daftar[j + 1].harga) {
                temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }
}

void urutkanProdukByStok(Produk daftar[], int jumlah) {
    int i, j;
    Produk temp;

    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - 1 - i; j++) {
            if (daftar[j].stok > daftar[j + 1].stok) {
                temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }
}

void menuAdmin() {
    int pilihan;

    do {
        tampilkanHeader("MENU ADMIN");
        printf("1. Kelola Akun User\n");
        printf("2. Kelola Produk (Tambah, Edit, Hapus)\n");
        printf("3. Kelola Stok Produk\n");
        printf("4. Pengelolaan Data Produk (Sorting)\n");
        printf("5. Cari Akun User\n");
        printf("6. Laporan Penjualan & Riwayat\n");
        printf("0. Logout (Kembali ke Menu Utama)\n");
        printf("--------------------------------------------------\n");
        printf("Masukkan pilihan: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                kelolaAkunUserAdmin();
                break;
            case 2:
                kelolaProdukAdmin();
                break;
            case 3:
                kelolaStokAdmin();
                break;
            case 4:
                pengelolaanDataProdukAdmin();
                break;
            case 5:
                cariAkunUserAdmin();
                break;
            case 6:
                laporanPenjualanAdmin();
                break;
            case 0:
                printf("\nLogout Admin berhasil!\n");
                break;
            default:
                printf("\nPilihan tidak valid!\n");
                break;
        }
    } while (pilihan != 0);
}

void kelolaProdukAdmin() {
    int pilihan;

    do {
        tampilkanHeader("KELOLA PRODUK");
        printf("1. Tambah Produk\n");
        printf("2. Ubah Detail Produk\n");
        printf("3. Hapus Produk\n");
        printf("0. Kembali ke Menu Admin\n");
        printf("--------------------------------------------------\n");
        printf("Masukkan pilihan: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                tambahProdukAdmin();
                break;
            case 2:
                editProdukAdmin();
                break;
            case 3:
                hapusProdukAdmin();
                break;
            case 0:
                break;
            default:
                printf("\nPilihan tidak valid!\n");
                break;
        }
    } while (pilihan != 0);
}

void tambahProdukAdmin() {
    Produk daftarProduk[MAX_PRODUK];
    int jumlahProduk = bacaSemuaProduk(daftarProduk);
    Produk baru;
    int i;
    FILE *fp;

    tampilkanHeader("TAMBAH PRODUK BARU");

    printf("ID Produk   : ");
    scanf("%d", &baru.id);

    for (i = 0; i < jumlahProduk; i++) {
        if (daftarProduk[i].id == baru.id) {
            printf("ID Produk sudah digunakan!\n");
            return;
        }
    }

    printf("Nama Produk : ");
    scanf(" %[^\n]", baru.nama);
    printf("Kategori    : ");
    scanf(" %[^\n]", baru.kategori);
    printf("Harga (Rp)  : ");
    scanf("%d", &baru.harga);
    printf("Stok Awal   : ");
    scanf("%d", &baru.stok);

    fp = fopen(FILE_PRODUK, "ab");
    if (fp == NULL) {
        printf("Gagal membuka file produk!\n");
        return;
    }
    fwrite(&baru, sizeof(Produk), 1, fp);
    fclose(fp);

    printf("\nProduk berhasil ditambahkan!\n");
}

void editProdukAdmin() {
    Produk daftarProduk[MAX_PRODUK];
    int jumlahProduk = bacaSemuaProduk(daftarProduk);
    int idCari, idx = -1;
    int i;

    tampilkanHeader("UBAH DETAIL PRODUK");

    for (i = 0; i < jumlahProduk; i++) {
        printf("[%d] %s | %s | Rp %d | Stok: %d\n",
               daftarProduk[i].id, daftarProduk[i].nama,
               daftarProduk[i].kategori, daftarProduk[i].harga, daftarProduk[i].stok);
    }

    printf("\nMasukkan ID Produk yang diubah: ");
    scanf("%d", &idCari);

    for (i = 0; i < jumlahProduk; i++) {
        if (daftarProduk[i].id == idCari) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Produk tidak ditemukan!\n");
        return;
    }

    printf("Nama Baru     : ");
    scanf(" %[^\n]", daftarProduk[idx].nama);
    printf("Kategori Baru : ");
    scanf(" %[^\n]", daftarProduk[idx].kategori);
    printf("Harga Baru    : ");
    scanf("%d", &daftarProduk[idx].harga);
    printf("Stok Baru     : ");
    scanf("%d", &daftarProduk[idx].stok);

    simpanSemuaProduk(daftarProduk, jumlahProduk);
    printf("\nDetail produk berhasil diubah!\n");
}

void hapusProdukAdmin() {
    Produk daftarProduk[MAX_PRODUK];
    int jumlahProduk = bacaSemuaProduk(daftarProduk);
    int idHapus, idx = -1;
    char konfirmasi;
    int i;

    tampilkanHeader("HAPUS PRODUK");

    for (i = 0; i < jumlahProduk; i++) {
        printf("[%d] %s | %s | Rp %d | Stok: %d\n",
               daftarProduk[i].id, daftarProduk[i].nama,
               daftarProduk[i].kategori, daftarProduk[i].harga, daftarProduk[i].stok);
    }

    printf("\nMasukkan ID Produk yang dihapus: ");
    scanf("%d", &idHapus);

    for (i = 0; i < jumlahProduk; i++) {
        if (daftarProduk[i].id == idHapus) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Produk tidak ditemukan!\n");
        return;
    }

    printf("Yakin hapus '%s'? (y/n): ", daftarProduk[idx].nama);
    scanf(" %c", &konfirmasi);

    if (konfirmasi != 'y' && konfirmasi != 'Y') {
        printf("Penghapusan dibatalkan.\n");
        return;
    }

    for (i = idx; i < jumlahProduk - 1; i++) {
        daftarProduk[i] = daftarProduk[i + 1];
    }
    jumlahProduk--;

    simpanSemuaProduk(daftarProduk, jumlahProduk);
    printf("\nProduk berhasil dihapus!\n");
}

void kelolaStokAdmin() {
    Produk daftarProduk[MAX_PRODUK];
    int jumlahProduk = bacaSemuaProduk(daftarProduk);
    int idPilih, aksi, jumlahUbah, idx = -1;
    int i;

    tampilkanHeader("KELOLA STOK PRODUK");

    for (i = 0; i < jumlahProduk; i++) {
        printf("[%d] %-20s | Stok: %d\n",
               daftarProduk[i].id, daftarProduk[i].nama, daftarProduk[i].stok);
    }

    printf("\nMasukkan ID Produk: ");
    scanf("%d", &idPilih);

    for (i = 0; i < jumlahProduk; i++) {
        if (daftarProduk[i].id == idPilih) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Produk tidak ditemukan!\n");
        return;
    }

    printf("1. Tambah Stok\n");
    printf("2. Kurangi Stok\n");
    printf("Pilih aksi (1/2): ");
    scanf("%d", &aksi);

    printf("Masukkan jumlah: ");
    scanf("%d", &jumlahUbah);

    if (jumlahUbah <= 0) {
        printf("Jumlah tidak valid!\n");
        return;
    }

    if (aksi == 1) {
        daftarProduk[idx].stok = daftarProduk[idx].stok + jumlahUbah;
    } else if (aksi == 2) {
        if (jumlahUbah > daftarProduk[idx].stok) {
            printf("Stok tidak mencukupi untuk dikurangi!\n");
            return;
        }
        daftarProduk[idx].stok = daftarProduk[idx].stok - jumlahUbah;
    } else {
        printf("Aksi tidak valid!\n");
        return;
    }

    simpanSemuaProduk(daftarProduk, jumlahProduk);
    printf("\nStok berhasil diperbarui! Sisa stok '%s': %d\n",
           daftarProduk[idx].nama, daftarProduk[idx].stok);
}

void pengelolaanDataProdukAdmin() {
    Produk daftarProduk[MAX_PRODUK];
    int jumlahProduk = bacaSemuaProduk(daftarProduk);
    int pilihan;
    int i;

    tampilkanHeader("PENGELOLAAN DATA PRODUK (SORTING)");

    if (jumlahProduk == 0) {
        printf("Belum ada data produk.\n");
        return;
    }

    printf("Urutkan produk berdasarkan:\n");
    printf("1. ID Produk\n");
    printf("2. Nama Produk\n");
    printf("3. Harga\n");
    printf("4. Jumlah Stok\n");
    printf("Pilihan: ");
    scanf("%d", &pilihan);

    switch (pilihan) {
        case 1:
            urutkanProdukByID(daftarProduk, jumlahProduk);
            break;
        case 2:
            urutkanProdukByNama(daftarProduk, jumlahProduk);
            break;
        case 3:
            urutkanProdukByHarga(daftarProduk, jumlahProduk);
            break;
        case 4:
            urutkanProdukByStok(daftarProduk, jumlahProduk);
            break;
        default:
            urutkanProdukByID(daftarProduk, jumlahProduk);
            break;
    }

    printf("\n%-5s | %-20s | %-10s | %-10s | %-5s\n",
           "ID", "Nama Produk", "Kategori", "Harga", "Stok");
    printf("--------------------------------------------------------------\n");
    for (i = 0; i < jumlahProduk; i++) {
        printf("%-5d | %-20s | %-10s | Rp %-7d | %-5d\n",
               daftarProduk[i].id,
               daftarProduk[i].nama,
               daftarProduk[i].kategori,
               daftarProduk[i].harga,
               daftarProduk[i].stok);
    }
}
