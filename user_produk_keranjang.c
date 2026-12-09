// Anggota 4: Lihat & Cari Produk + Keranjang Belanja

#include <stdio.h>
#include <string.h>
#include "dvends.h"

void urutkanProdukByNama(Produk daftar[], int jumlah) {
    int i, j;
    Produk temp;

    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - 1 - i; j++) {
            if (strcmp(daftar[j].nama, daftar[j + 1].nama) > 0) {
                temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }
}

int hitungTotalKeranjang(ItemKeranjang keranjang[], int jumlah) {
    int total = 0;
    int i;

    for (i = 0; i < jumlah; i++) {
        total = total + (keranjang[i].harga * keranjang[i].jumlah);
    }
    return total;
}

void lihatDanCariProduk() {
    Produk daftarProduk[MAX_PRODUK];
    int jumlahProduk = bacaSemuaProduk(daftarProduk);
    char kataKunci[50];
    int i;
    int ditemukan = 0;

    tampilkanHeader("LIHAT & CARI PRODUK");

    if (jumlahProduk == 0) {
        printf("Belum ada produk tersedia.\n");
        return;
    }

    urutkanProdukByNama(daftarProduk, jumlahProduk);

    printf("%-5s | %-20s | %-10s | %-10s | %-5s\n",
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

    printf("\nMasukkan nama produk (kata kunci) yang dicari (ketik '-' untuk lewati): ");
    scanf(" %[^\n]", kataKunci);

    if (strcmp(kataKunci, "-") == 0) {
        return;
    }

    printf("\nHasil Pencarian:\n");
    for (i = 0; i < jumlahProduk; i++) {
        if (strstr(daftarProduk[i].nama, kataKunci) != NULL) {
            printf("[%d] %s | %s | Rp %d | Stok: %d\n",
                   daftarProduk[i].id,
                   daftarProduk[i].nama,
                   daftarProduk[i].kategori,
                   daftarProduk[i].harga,
                   daftarProduk[i].stok);
            ditemukan = 1;
        }
    }

    if (ditemukan == 0) {
        printf("Produk tidak ditemukan.\n");
    }
}

void menuKeranjangBelanja() {
    ItemKeranjang keranjang[MAX_KERANJANG];
    int jumlahKeranjang;
    int totalSementara;
    int pilihan;
    int i;

    do {
        jumlahKeranjang = bacaKeranjang(keranjang);
        totalSementara = hitungTotalKeranjang(keranjang, jumlahKeranjang);

        tampilkanHeader("KERANJANG BELANJA");
        if (jumlahKeranjang == 0) {
            printf("(Keranjang masih kosong)\n");
        } else {
            printf("%-5s | %-20s | %-10s | %-5s | %-10s\n",
                   "ID", "Nama Produk", "Harga", "Qty", "Subtotal");
            printf("---------------------------------------------------------------\n");
            for (i = 0; i < jumlahKeranjang; i++) {
                printf("%-5d | %-20s | Rp %-7d | %-5d | Rp %-7d\n",
                       keranjang[i].idProduk,
                       keranjang[i].namaProduk,
                       keranjang[i].harga,
                       keranjang[i].jumlah,
                       keranjang[i].harga * keranjang[i].jumlah);
            }
            printf("---------------------------------------------------------------\n");
            printf("Total Harga Sementara: Rp %d\n", totalSementara);
        }

        printf("\n1. Tambah Item ke Keranjang\n");
        printf("2. Ubah Jumlah Item\n");
        printf("3. Hapus Item dari Keranjang\n");
        printf("4. Kembali ke Menu User\n");
        printf("--------------------------------------------------\n");
        printf("Masukkan pilihan: ");
        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                tambahItemKeKeranjang();
                break;
            case 2:
                ubahJumlahItemKeranjang();
                break;
            case 3:
                hapusItemDariKeranjang();
                break;
            case 4:
                break;
            default:
                printf("\nPilihan tidak valid!\n");
                break;
        }
    } while (pilihan != 4);
}

void tambahItemKeKeranjang() {
    Produk daftarProduk[MAX_PRODUK];
    ItemKeranjang keranjang[MAX_KERANJANG];
    ItemKeranjang itemBaru;
    int jumlahProduk = bacaSemuaProduk(daftarProduk);
    int jumlahKeranjang = bacaKeranjang(keranjang);
    int idPilih, qty, idxProduk = -1;
    int i;
    FILE *fp;

    tampilkanHeader("TAMBAH ITEM KE KERANJANG");

    for (i = 0; i < jumlahProduk; i++) {
        printf("[%d] %-20s | Rp %-7d | Stok: %d\n",
               daftarProduk[i].id, daftarProduk[i].nama,
               daftarProduk[i].harga, daftarProduk[i].stok);
    }

    printf("\nMasukkan ID Produk : ");
    scanf("%d", &idPilih);

    for (i = 0; i < jumlahProduk; i++) {
        if (daftarProduk[i].id == idPilih) {
            idxProduk = i;
            break;
        }
    }

    if (idxProduk == -1) {
        printf("Produk tidak ditemukan!\n");
        return;
    }

    printf("Masukkan Jumlah    : ");
    scanf("%d", &qty);

    if (qty <= 0 || qty > daftarProduk[idxProduk].stok) {
        printf("Jumlah tidak valid atau melebihi stok!\n");
        return;
    }

    for (i = 0; i < jumlahKeranjang; i++) {
        if (keranjang[i].idProduk == idPilih) {
            if (keranjang[i].jumlah + qty > daftarProduk[idxProduk].stok) {
                printf("Total jumlah melebihi stok!\n");
                return;
            }
            keranjang[i].jumlah = keranjang[i].jumlah + qty;
            simpanKeranjang(keranjang, jumlahKeranjang);
            printf("\nJumlah item di keranjang diperbarui!\n");
            return;
        }
    }

    itemBaru.idProduk = daftarProduk[idxProduk].id;
    strcpy(itemBaru.namaProduk, daftarProduk[idxProduk].nama);
    itemBaru.harga = daftarProduk[idxProduk].harga;
    itemBaru.jumlah = qty;

    fp = fopen(FILE_KERANJANG, "ab");
    if (fp == NULL) {
        printf("Gagal membuka file keranjang!\n");
        return;
    }
    fwrite(&itemBaru, sizeof(ItemKeranjang), 1, fp);
    fclose(fp);

    printf("\nItem berhasil ditambahkan ke keranjang!\n");
}

void ubahJumlahItemKeranjang() {
    ItemKeranjang keranjang[MAX_KERANJANG];
    Produk daftarProduk[MAX_PRODUK];
    int jumlahKeranjang = bacaKeranjang(keranjang);
    int jumlahProduk = bacaSemuaProduk(daftarProduk);
    int idPilih, jumlahBaru, stokTersedia = 0;
    int i, j;

    tampilkanHeader("UBAH JUMLAH ITEM");

    if (jumlahKeranjang == 0) {
        printf("Keranjang masih kosong.\n");
        return;
    }

    printf("Masukkan ID Produk yang ingin diubah: ");
    scanf("%d", &idPilih);

    for (i = 0; i < jumlahKeranjang; i++) {
        if (keranjang[i].idProduk == idPilih) {
            for (j = 0; j < jumlahProduk; j++) {
                if (daftarProduk[j].id == idPilih) {
                    stokTersedia = daftarProduk[j].stok;
                    break;
                }
            }

            printf("Produk: %s (Stok tersedia: %d)\n", keranjang[i].namaProduk, stokTersedia);
            printf("Masukkan jumlah baru: ");
            scanf("%d", &jumlahBaru);

            if (jumlahBaru <= 0 || jumlahBaru > stokTersedia) {
                printf("Jumlah tidak valid atau melebihi stok!\n");
                return;
            }

            keranjang[i].jumlah = jumlahBaru;
            simpanKeranjang(keranjang, jumlahKeranjang);
            printf("\nJumlah item berhasil diubah!\n");
            return;
        }
    }

    printf("Item tidak ditemukan di keranjang!\n");
}

void hapusItemDariKeranjang() {
    char namaHapus[50];
    ItemKeranjang item;
    int ditemukan = 0;
    FILE *fpAsli, *fpTemp;

    tampilkanHeader("HAPUS ITEM KERANJANG");

    fpAsli = fopen(FILE_KERANJANG, "rb");
    if (fpAsli == NULL) {
        printf("Keranjang masih kosong.\n");
        return;
    }

    fpTemp = fopen(FILE_TEMP, "wb");
    if (fpTemp == NULL) {
        fclose(fpAsli);
        printf("Gagal membuat file sementara.\n");
        return;
    }

    printf("Masukkan nama item yang ingin dihapus: ");
    scanf(" %[^\n]", namaHapus);

    while (fread(&item, sizeof(ItemKeranjang), 1, fpAsli) == 1) {
        if (strcmp(item.namaProduk, namaHapus) == 0 && ditemukan == 0) {
            ditemukan = 1;
        } else {
            fwrite(&item, sizeof(ItemKeranjang), 1, fpTemp);
        }
    }

    fclose(fpAsli);
    fclose(fpTemp);

    remove(FILE_KERANJANG);
    rename(FILE_TEMP, FILE_KERANJANG);

    if (ditemukan == 1) {
        printf("\nItem '%s' berhasil dihapus dari keranjang!\n", namaHapus);
    } else {
        printf("\nItem '%s' tidak ditemukan di keranjang.\n", namaHapus);
    }
}
