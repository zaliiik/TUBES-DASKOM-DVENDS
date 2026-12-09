// Anggota 5: Checkout, Konversi Mata Uang & Riwayat User

#include <stdio.h>
#include <string.h>
#include "dvends.h"

void checkoutPembelian(char usernameLogin[], int *totalTerakhir) {
    ItemKeranjang keranjang[MAX_KERANJANG];
    Produk daftarProduk[MAX_PRODUK];
    User daftarUser[MAX_USERS];
    Riwayat trx;
    int jumlahKeranjang = bacaKeranjang(keranjang);
    int jumlahProduk = bacaSemuaProduk(daftarProduk);
    int jumlahUser = bacaSemuaUser(daftarUser);
    int idxUser = -1;
    int totalBayar, metode, uangTunai = 0, kembalian = 0;
    char konfirmasi;
    char tanggal[20];
    int i, j;
    FILE *fpRiwayat;

    tampilkanHeader("CHECKOUT PEMBELIAN");

    if (jumlahKeranjang == 0) {
        printf("Keranjang kosong!\n");
        return;
    }

    for (i = 0; i < jumlahUser; i++) {
        if (strcmp(daftarUser[i].username, usernameLogin) == 0) {
            idxUser = i;
            break;
        }
    }

    if (idxUser == -1) {
        printf("Data user tidak ditemukan.\n");
        return;
    }

    totalBayar = hitungTotalKeranjang(keranjang, jumlahKeranjang);

    printf("Isi Keranjang:\n");
    for (i = 0; i < jumlahKeranjang; i++) {
        printf("- %s x%d = Rp %d\n",
               keranjang[i].namaProduk,
               keranjang[i].jumlah,
               keranjang[i].harga * keranjang[i].jumlah);
    }
    printf("--------------------------------------------------\n");
    printf("Total Bayar : Rp %d\n", totalBayar);
    printf("Saldo Anda  : Rp %d\n", daftarUser[idxUser].saldo);

    printf("\nKonfirmasi lanjut checkout? (y/n): ");
    scanf(" %c", &konfirmasi);

    if (konfirmasi != 'y' && konfirmasi != 'Y') {
        printf("\nCheckout dibatalkan.\n");
        return;
    }

    for (i = 0; i < jumlahKeranjang; i++) {
        int indeks = -1;
        for (j = 0; j < jumlahProduk; j++) {
            if (daftarProduk[j].id == keranjang[i].idProduk) {
                indeks = j;
                break;
            }
        }
        if (indeks == -1 || daftarProduk[indeks].stok < keranjang[i].jumlah) {
            printf("\nStok tidak mencukupi untuk '%s'!\n", keranjang[i].namaProduk);
            return;
        }
    }

    printf("\nPilih Metode Pembayaran:\n");
    printf("1. Saldo Akun\n");
    printf("2. Tunai (Cash)\n");
    printf("Pilihan: ");
    scanf("%d", &metode);

    if (metode == 1) {
        if (daftarUser[idxUser].saldo < totalBayar) {
            printf("\nSaldo tidak cukup, silahkan top-up!\n");
            return;
        }
        daftarUser[idxUser].saldo = daftarUser[idxUser].saldo - totalBayar;
    } else if (metode == 2) {
        printf("Masukkan nominal pembayaran (Rp): ");
        scanf("%d", &uangTunai);
        if (uangTunai < totalBayar) {
            printf("\nUang tunai tidak cukup! Checkout dibatalkan.\n");
            return;
        }
        kembalian = uangTunai - totalBayar;
    } else {
        printf("\nMetode tidak valid!\n");
        return;
    }

    printf("Masukkan Tanggal Transaksi (contoh 09-12-2026): ");
    scanf(" %[^\n]", tanggal);

    strcpy(trx.tanggal, tanggal);
    strcpy(trx.username, usernameLogin);
    strcpy(trx.detailProduk, "");
    trx.totalHarga = totalBayar;

    for (i = 0; i < jumlahKeranjang; i++) {
        for (j = 0; j < jumlahProduk; j++) {
            if (daftarProduk[j].id == keranjang[i].idProduk) {
                daftarProduk[j].stok = daftarProduk[j].stok - keranjang[i].jumlah;
                break;
            }
        }

        if (i > 0) {
            strcat(trx.detailProduk, ", ");
        }
        strcat(trx.detailProduk, keranjang[i].namaProduk);
    }

    simpanSemuaUser(daftarUser, jumlahUser);
    simpanSemuaProduk(daftarProduk, jumlahProduk);

    fpRiwayat = fopen(FILE_RIWAYAT, "ab");
    if (fpRiwayat != NULL) {
        fwrite(&trx, sizeof(Riwayat), 1, fpRiwayat);
        fclose(fpRiwayat);
    }

    remove(FILE_KERANJANG);
    *totalTerakhir = totalBayar;

    printf("\n==================================================\n");
    printf("              STRUK TRANSAKSI DVends\n");
    printf("==================================================\n");
    printf("Tanggal     : %s\n", trx.tanggal);
    printf("Pembeli     : %s\n", daftarUser[idxUser].nama);
    printf("Produk      : %s\n", trx.detailProduk);
    printf("Total Bayar : Rp %d\n", totalBayar);
    if (metode == 1) {
        printf("Sisa Saldo  : Rp %d\n", daftarUser[idxUser].saldo);
    } else {
        printf("Tunai       : Rp %d\n", uangTunai);
        printf("Kembalian   : Rp %d\n", kembalian);
    }
    printf("==================================================\n");
    printf("Checkout berhasil!\n");
}

void konversiMataUang(int totalTerakhir) {
    ItemKeranjang keranjang[MAX_KERANJANG];
    int jumlahKeranjang = bacaKeranjang(keranjang);
    int totalIDR = 0;
    float kursUSD = KURS_USD;
    float hasilUSD = 0;

    tampilkanHeader("KONVERSI MATA UANG (IDR -> USD)");
    printf("Kurs hari ini : 1 USD = Rp %.0f\n", kursUSD);
    printf("--------------------------------------------------\n");

    if (jumlahKeranjang > 0) {
        totalIDR = hitungTotalKeranjang(keranjang, jumlahKeranjang);
    } else {
        totalIDR = totalTerakhir;
    }

    if (totalIDR > 0) {
        hasilUSD = (float)totalIDR / kursUSD;
        printf("Total IDR     : Rp %d\n", totalIDR);
        printf("Kurs USD      : Rp %.0f\n", kursUSD);
        printf("Hasil USD     : $ %.2f\n", hasilUSD);
    } else {
        printf("Tidak ada total pembayaran.\n");
    }
}

void riwayatPembelianUser(char usernameLogin[]) {
    Riwayat daftarRiwayat[MAX_RIWAYAT];
    int jumlahRiwayat = bacaSemuaRiwayat(daftarRiwayat);
    int i;
    int ditemukan = 0;

    tampilkanHeader("RIWAYAT PEMBELIAN");

    if (jumlahRiwayat == 0) {
        printf("Belum ada riwayat transaksi.\n");
        return;
    }

    for (i = 0; i < jumlahRiwayat; i++) {
        if (strcmp(daftarRiwayat[i].username, usernameLogin) == 0) {
            printf("Tanggal : %s | Produk : %s | Total : Rp %d\n",
                   daftarRiwayat[i].tanggal,
                   daftarRiwayat[i].detailProduk,
                   daftarRiwayat[i].totalHarga);
            ditemukan = 1;
        }
    }

    if (ditemukan == 0) {
        printf("Anda belum memiliki riwayat pembelian.\n");
    }
}
