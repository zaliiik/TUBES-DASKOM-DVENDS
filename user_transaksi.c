// Bagian Anggota 5: Checkout, Struk, Konversi Mata Uang & Riwayat Pembelian

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAKS_USER    100
#define MAKS_PRODUK  100
#define MAKS_RIWAYAT 500
#define MAKS_TUNAI   1000000000
#define KURS_USD     18392.0

struct User {
    char nama[50];
    char username[30];
    char password[30];
    int saldo;
};

struct Produk {
    int id;
    char nama[50];
    char kategori[30];
    int harga;
    int stok;
};

struct Keranjang {
    int idProduk;
    int indeks;
    int jumlah;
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
bool tanggalValid(char teks[]);
int bacaUser(struct User daftarUser[]);
int bacaProduk(struct Produk daftarProduk[]);
void simpanProduk(struct Produk daftarProduk[], int jumlahProduk);
int bacaRiwayat(struct Riwayat riwayat[]);
void simpanRiwayat(struct Riwayat riwayat[], int jumlahRiwayat);
int cariIndeksUserByUsername(struct User daftarUser[], int jumlahUser, char username[]);
int cariIndeksProdukByID(struct Produk daftarProduk[], int jumlahProduk, int idCari);
int hitungTotalKeranjang(struct Keranjang keranjang[], int jumlahKeranjang, struct Produk daftarProduk[], int jumlahProduk);
void tampilkanKeranjangLCD(struct Keranjang keranjang[], int jumlahKeranjang, struct Produk daftarProduk[], int jumlahProduk);

// Memastikan stok seluruh item keranjang cukup sebelum checkout
bool cekKetersediaanStokKeranjang(struct Keranjang keranjang[], int jumlahKeranjang, struct Produk daftarProduk[], int jumlahProduk) {
    bool stokCukup = true;
    int indeks = -1;
    int i;

    for (i = 0; i < jumlahKeranjang; i++) {
        indeks = cariIndeksProdukByID(daftarProduk, jumlahProduk, keranjang[i].idProduk);
        if (indeks == -1) {
            printf("[!] Produk ID %d tidak ditemukan.\n", keranjang[i].idProduk);
            stokCukup = false;
        } else if (daftarProduk[indeks].stok < keranjang[i].jumlah) {
            printf("[!] Stok %s kurang (minta %d, sisa %d).\n", daftarProduk[indeks].nama, keranjang[i].jumlah, daftarProduk[indeks].stok);
            stokCukup = false;
        }
    }
    return stokCukup;
}

void cariNamaUserDariFile(char username[], char hasilNama[]) {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;
    int indeks = -1;

    jumlahUser = bacaUser(daftarUser);
    indeks = cariIndeksUserByUsername(daftarUser, jumlahUser, username);
    if (indeks != -1) {
        strcpy(hasilNama, daftarUser[indeks].nama);
    } else {
        strcpy(hasilNama, username);
    }
}

void cetakStrukTransaksiLCD(char tanggal[], char namaPembeli[], char username[], struct Keranjang keranjang[], int jumlahKeranjang, struct Produk daftarProduk[], int jumlahProduk, int totalBayar, int uangBayar, int kembalian) {
    int indeks = -1;
    int subtotal = 0;
    float hasilUSD = 0.0;
    int i;

    hasilUSD = (float)totalBayar / KURS_USD;
    printf("\n");
    tampilkanGarisBatas();
    printf("                 STRUK TRANSAKSI DVends\n");
    tampilkanGarisTipis();
    printf("  Tanggal : %s\n", tanggal);
    printf("  Pembeli : %s (%s)\n", namaPembeli, username);
    tampilkanGarisTipis();

    for (i = 0; i < jumlahKeranjang; i++) {
        indeks = cariIndeksProdukByID(daftarProduk, jumlahProduk, keranjang[i].idProduk);
        if (indeks != -1) {
            subtotal = daftarProduk[indeks].harga * keranjang[i].jumlah;
            printf("  %d. %s (Rp ", i + 1, daftarProduk[indeks].nama);
            cetakRupiah(daftarProduk[indeks].harga);
            printf(" x %d) = Rp ", keranjang[i].jumlah);
            cetakRupiah(subtotal);
            printf("\n");
        }
    }

    tampilkanGarisTipis();
    printf("  Total Tagihan : Rp ");
    cetakRupiah(totalBayar);
    printf(" ($ %f)\n", hasilUSD);
    printf("  Tunai Dibayar : Rp ");
    cetakRupiah(uangBayar);
    printf("\n");
    printf("  Kembalian     : Rp ");
    cetakRupiah(kembalian);
    printf("\n");
    tampilkanGarisBatas();
}

void checkoutPembelian(char username[], struct Keranjang keranjang[], int *jumlahKeranjang, int *totalSementara, int *totalTerakhir) {
    struct Produk daftarProduk[MAKS_PRODUK];
    struct Riwayat riwayat[MAKS_RIWAYAT];
    int jumlahProduk = 0;
    int jumlahRiwayat = 0;

    char namaPembeli[50];
    char tanggalInput[20];
    char buangBaris[50];
    int totalBayar = 0;
    int uangBayar = 0;
    int kembalian = 0;
    int konfirmasi = 0;
    int indeks = -1;
    bool stokCukup = true;
    int i;

    tampilkanHeader("CHECKOUT PEMBELIAN");

    if (*jumlahKeranjang == 0) {
        printf("\n[!] Keranjang masih kosong.\n");
        system("pause");
        return;
    }

    jumlahProduk = bacaProduk(daftarProduk);
    jumlahRiwayat = bacaRiwayat(riwayat);

    if (jumlahRiwayat + *jumlahKeranjang > MAKS_RIWAYAT) {
        printf("\n[!] Penyimpanan riwayat penuh.\n");
        system("pause");
        return;
    }

    stokCukup = cekKetersediaanStokKeranjang(keranjang, *jumlahKeranjang, daftarProduk, jumlahProduk);
    if (stokCukup == false) {
        printf("\n[!] Stok tidak mencukupi. Checkout dibatalkan.\n");
        system("pause");
        return;
    }

    *totalSementara = hitungTotalKeranjang(keranjang, *jumlahKeranjang, daftarProduk, jumlahProduk);
    totalBayar = *totalSementara;
    tampilkanKeranjangLCD(keranjang, *jumlahKeranjang, daftarProduk, jumlahProduk);

    printf("\nLanjutkan pembayaran tunai? (1. Ya / 2. Batal): ");
    scanf("%d", &konfirmasi);
    if (konfirmasi != 1) {
        printf("\nCheckout dibatalkan.\n");
        system("pause");
        return;
    }

    printf("Total Tagihan : Rp ");
    cetakRupiah(totalBayar);
    printf("\nMasukkan uang tunai : Rp ");
    scanf("%d", &uangBayar);

    // Stok tidak dipotong jika nominal bayar kurang dari total tagihan
    if (uangBayar < totalBayar) {
        printf("\n[!] Uang tunai kurang. Stok produk tidak dipotong.\n");
        system("pause");
        return;
    }

    if (uangBayar > MAKS_TUNAI) {
        printf("\n[!] Nominal uang tunai melebihi batas transaksi (Rp 1.000.000.000).\n");
        system("pause");
        return;
    }

    fgets(buangBaris, sizeof(buangBaris), stdin);
    printf("Masukkan tanggal (dd-mm-yyyy, contoh 10-12-2026): ");
    if (bacaBarisAman(tanggalInput, sizeof(tanggalInput)) == false || tanggalValid(tanggalInput) == false) {
        printf("\n[!] Format tanggal harus dd-mm-yyyy (contoh: 10-12-2026). Stok produk tidak dipotong.\n");
        system("pause");
        return;
    }

    kembalian = uangBayar - totalBayar;
    cariNamaUserDariFile(username, namaPembeli);

    for (i = 0; i < *jumlahKeranjang; i++) {
        indeks = cariIndeksProdukByID(daftarProduk, jumlahProduk, keranjang[i].idProduk);
        if (indeks != -1) {
            daftarProduk[indeks].stok = daftarProduk[indeks].stok - keranjang[i].jumlah;

            strcpy(riwayat[jumlahRiwayat].tanggal, tanggalInput);
            strcpy(riwayat[jumlahRiwayat].username, username);
            strcpy(riwayat[jumlahRiwayat].namaUser, namaPembeli);
            strcpy(riwayat[jumlahRiwayat].namaProduk, daftarProduk[indeks].nama);
            riwayat[jumlahRiwayat].jumlah = keranjang[i].jumlah;
            riwayat[jumlahRiwayat].total = daftarProduk[indeks].harga * keranjang[i].jumlah;
            jumlahRiwayat++;
        }
    }

    simpanProduk(daftarProduk, jumlahProduk);
    simpanRiwayat(riwayat, jumlahRiwayat);

    cetakStrukTransaksiLCD(tanggalInput, namaPembeli, username, keranjang, *jumlahKeranjang, daftarProduk, jumlahProduk, totalBayar, uangBayar, kembalian);
    *totalTerakhir = totalBayar;
    *jumlahKeranjang = 0;
    *totalSementara = 0;
    system("pause");
}

void konversiMataUang(struct Keranjang keranjang[], int jumlahKeranjang, int totalTerakhir) {
    struct Produk daftarProduk[MAKS_PRODUK];
    int jumlahProduk = 0;
    int totalIDR = 0;
    int nominalManual = 0;
    float kursUSD = KURS_USD;
    float hasilUSD = 0.0;
    int pilihan = 0;

    do {
        jumlahProduk = bacaProduk(daftarProduk);
        tampilkanHeader("KONVERSI MATA UANG (IDR KE USD)");
        printf("  Kurs Tetap : 1 USD = Rp ");
        cetakRupiah((int)kursUSD);
        printf("\n");
        tampilkanGarisBatas();

        printf("  [1] Konversi Total Pembayaran (Keranjang / Transaksi Terakhir)\n");
        printf("  [2] Simulasi Konversi Nominal IDR\n");
        printf("  [3] Kembali\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-3): ");
        pilihan = bacaPilihanMenu(3);

        if (pilihan == 1) {
            if (jumlahKeranjang > 0) {
                totalIDR = hitungTotalKeranjang(keranjang, jumlahKeranjang, daftarProduk, jumlahProduk);
            } else {
                totalIDR = totalTerakhir;
            }

            if (totalIDR <= 0) {
                printf("\n[!] Tidak ada total pembayaran. Isi keranjang atau checkout dulu.\n");
            } else {
                hasilUSD = (float)totalIDR / kursUSD;
                printf("\nTotal IDR : Rp ");
                cetakRupiah(totalIDR);
                printf("\nHasil USD : $ %f\n", hasilUSD);
            }
            system("pause");
        } else if (pilihan == 2) {
            printf("Masukkan nominal IDR : Rp ");
            scanf("%d", &nominalManual);
            if (nominalManual <= 0) {
                printf("\n[!] Nominal harus lebih dari 0.\n");
            } else {
                hasilUSD = (float)nominalManual / kursUSD;
                printf("Rp ");
                cetakRupiah(nominalManual);
                printf(" = $ %f\n", hasilUSD);
            }
            system("pause");
        } else if (pilihan != 3) {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihan != 3);
}

void riwayatPembelianUser(char username[]) {
    struct Riwayat riwayat[MAKS_RIWAYAT];
    int jumlahRiwayat = 0;
    int nomor = 0;
    int totalPengeluaran = 0;
    int i;

    tampilkanHeader("RIWAYAT PEMBELIAN SAYA");
    jumlahRiwayat = bacaRiwayat(riwayat);

    for (i = 0; i < jumlahRiwayat; i++) {
        if (strcmp(riwayat[i].username, username) == 0) {
            nomor++;
            totalPengeluaran = totalPengeluaran + riwayat[i].total;
            printf("  %d. [%s] %s (%d pcs) - Rp ", nomor, riwayat[i].tanggal, riwayat[i].namaProduk, riwayat[i].jumlah);
            cetakRupiah(riwayat[i].total);
            printf("\n");
        }
    }

    if (nomor == 0) {
        printf("Belum ada riwayat pembelian untuk akun %s.\n", username);
    } else {
        tampilkanGarisTipis();
        printf("Total Pengeluaran : Rp ");
        cetakRupiah(totalPengeluaran);
        printf("\n");
    }
    tampilkanGarisBatas();
    system("pause");
}
