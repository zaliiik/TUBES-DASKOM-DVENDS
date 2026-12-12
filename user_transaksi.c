// Bagian Anggota 5: Checkout Pembelian, Struk, Konversi Mata Uang & Riwayat Pembelian

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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
    char nama[50];
    int harga;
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

void tampilkanJudul(const char judul[]);
void cetakRupiah(long long angka);
void bacaTeks(char teks[], int ukuran);
int bacaAngka(int *hasil);
int bacaPilihan(int keluar);
int bandingkanTanpaCase(const char a[], const char b[]);
int tanggalValid(const char teks[]);
int cariUserDiFile(const char username[], struct User *hasil);
int cariProdukByIDFile(int idCari, struct Produk *hasil);
long long tampilkanKeranjang();

void checkoutPembelian(const char username[], long long *totalTerakhir);
void konversiMataUang(long long totalTerakhir);
void riwayatPembelianUser(const char username[]);

// Checkout langsung memakai struct & file biner (Cek_out_pembelian.png)
void checkoutPembelian(const char username[], long long *totalTerakhir) {
    FILE *fpKeranjang = fopen("keranjang.dat", "rb");
    FILE *fpProduk = NULL;
    FILE *fpUser = NULL;
    FILE *fpRiwayat = NULL;
    struct Keranjang k;
    struct Produk p;
    struct User u;
    struct Riwayat r;
    char tanggal[20];
    long long totalBayar = 0;
    long long kembalian = 0;
    int uangBayar = 0;
    int metode = 0;
    int idxUser = -1;
    int idxProduk = -1;
    int no = 0;

    tampilkanJudul("CHECKOUT PEMBELIAN");
    if (fpKeranjang == NULL) {
        printf("[!] Keranjang masih kosong.\n");
        return;
    }

    while (fread(&k, sizeof(struct Keranjang), 1, fpKeranjang) == 1) {
        if (cariProdukByIDFile(k.idProduk, &p) == -1 || p.stok < k.jumlah) {
            fclose(fpKeranjang);
            printf("[!] Stok produk tidak mencukupi. Checkout dibatalkan.\n");
            return;
        }
        totalBayar = totalBayar + (long long)p.harga * (long long)k.jumlah;
    }
    if (totalBayar <= 0) {
        fclose(fpKeranjang);
        printf("[!] Keranjang masih kosong.\n");
        return;
    }

    idxUser = cariUserDiFile(username, &u);
    if (idxUser == -1) {
        strcpy(u.nama, username);
        strcpy(u.username, username);
        u.saldo = 0;
    }
    printf("Total Tagihan : Rp ");
    cetakRupiah(totalBayar);
    printf("\n  [1] Bayar Saldo Akun (Saldo: Rp ");
    cetakRupiah((long long)u.saldo);
    printf(")\n  [2] Bayar Uang Tunai\n  [3] Batal\nPilih metode (1-3): ");
    if (bacaAngka(&metode) == 0 || (metode != 1 && metode != 2 && metode != 3)) {
        fclose(fpKeranjang);
        printf("[!] Metode pembayaran tidak valid.\n");
        return;
    }
    if (metode == 3) {
        fclose(fpKeranjang);
        printf("Checkout dibatalkan.\n");
        return;
    }

    if (metode == 1) {
        if (idxUser == -1 || (long long)u.saldo < totalBayar) {
            fclose(fpKeranjang);
            printf("[!] Saldo tidak cukup. Stok tidak dipotong.\n");
            return;
        }
    } else {
        printf("Masukkan uang tunai (Rp): ");
        if (bacaAngka(&uangBayar) == 0 || (long long)uangBayar < totalBayar || uangBayar > 1000000000) {
            fclose(fpKeranjang);
            printf("[!] Uang tunai tidak valid atau kurang. Stok tidak dipotong.\n");
            return;
        }
        kembalian = (long long)uangBayar - totalBayar;
    }

    printf("Masukkan tanggal (dd-mm-yyyy, contoh 10-12-2026): ");
    bacaTeks(tanggal, (int)sizeof(tanggal));
    if (tanggalValid(tanggal) == 0) {
        fclose(fpKeranjang);
        printf("[!] Format tanggal tidak valid. Stok tidak dipotong.\n");
        return;
    }

    // Potong stok di produk.dat ("rb+" + fseek), simpan riwayat ("ab"), cetak struk
    tampilkanJudul("STRUK TRANSAKSI DVends");
    printf("Tanggal : %s\nPembeli : %s (%s)\n", tanggal, u.nama, u.username);
    printf("--------------------------------------------------\n");

    fpProduk = fopen("produk.dat", "rb+");
    fpRiwayat = fopen("riwayat.dat", "ab");
    rewind(fpKeranjang);
    while (fread(&k, sizeof(struct Keranjang), 1, fpKeranjang) == 1) {
        idxProduk = cariProdukByIDFile(k.idProduk, &p);
        if (idxProduk != -1 && fpProduk != NULL) {
            p.stok = p.stok - k.jumlah;
            fseek(fpProduk, (long)idxProduk * (long)sizeof(struct Produk), SEEK_SET);
            fwrite(&p, sizeof(struct Produk), 1, fpProduk);
            fflush(fpProduk);

            no++;
            printf("  %d. %s (%d x Rp ", no, p.nama, k.jumlah);
            cetakRupiah((long long)p.harga);
            printf(") = Rp ");
            cetakRupiah((long long)p.harga * (long long)k.jumlah);
            printf("\n");

            if (fpRiwayat != NULL) {
                strcpy(r.tanggal, tanggal);
                strcpy(r.username, u.username);
                strcpy(r.namaUser, u.nama);
                strcpy(r.namaProduk, p.nama);
                r.jumlah = k.jumlah;
                r.total = p.harga * k.jumlah;
                fwrite(&r, sizeof(struct Riwayat), 1, fpRiwayat);
            }
        }
    }
    if (fpProduk != NULL) { fclose(fpProduk); }
    if (fpRiwayat != NULL) { fclose(fpRiwayat); }
    fclose(fpKeranjang);

    if (metode == 1 && idxUser != -1) {
        u.saldo = u.saldo - (int)totalBayar;
        fpUser = fopen("user.dat", "rb+");
        if (fpUser != NULL) {
            fseek(fpUser, (long)idxUser * (long)sizeof(struct User), SEEK_SET);
            fwrite(&u, sizeof(struct User), 1, fpUser);
            fflush(fpUser);
            fclose(fpUser);
        }
    }

    printf("--------------------------------------------------\n");
    printf("Total Tagihan : Rp ");
    cetakRupiah(totalBayar);
    printf(" ($ %.2f)\n", (double)totalBayar / 18390.0);
    if (metode == 1) {
        printf("Metode Bayar  : Saldo Akun\nSisa Saldo    : Rp ");
        cetakRupiah((long long)u.saldo);
        printf("\n");
    } else {
        printf("Tunai Dibayar : Rp ");
        cetakRupiah((long long)uangBayar);
        printf("\nKembalian     : Rp ");
        cetakRupiah(kembalian);
        printf("\n");
    }

    remove("keranjang.dat");
    *totalTerakhir = totalBayar;
}

// Konversi mata uang IDR ke USD kurs tetap 18.390 (Konversi_mata_uang.png)
void konversiMataUang(long long totalTerakhir) {
    double kursRupiah = 18390.0;
    double hasilUSD = 0.0;
    long long totalRupiah = 0;
    int rupiah = 0;
    int pilihan = 0;

    do {
        tampilkanJudul("KONVERSI MATA UANG (1 USD = Rp 18.390)");
        printf("  [1] Konversi Total Belanja / Transaksi Terakhir\n");
        printf("  [2] Simulasi Konversi Nominal IDR\n");
        printf("  [3] Kembali\n");
        printf("Pilih menu (1-3): ");
        pilihan = bacaPilihan(3);

        switch (pilihan) {
            case 1:
                totalRupiah = tampilkanKeranjang();
                if (totalRupiah <= 0) {
                    totalRupiah = totalTerakhir;
                }
                if (totalRupiah <= 0) {
                    printf("[!] Belum ada total pembayaran.\n");
                } else {
                    hasilUSD = (double)totalRupiah / kursRupiah;
                    printf("TotalRupiah : Rp ");
                    cetakRupiah(totalRupiah);
                    printf("\nHasilUSD    : $ %.2f\n", hasilUSD);
                }
                break;
            case 2:
                printf("Masukkan nominal IDR: Rp ");
                if (bacaAngka(&rupiah) == 0 || rupiah <= 0 || rupiah > 1000000000) {
                    printf("[!] Nominal tidak valid.\n");
                } else {
                    hasilUSD = (double)rupiah / kursRupiah;
                    printf("TotalRupiah : Rp ");
                    cetakRupiah((long long)rupiah);
                    printf("\nHasilUSD    : $ %.2f\n", hasilUSD);
                }
                break;
            case 3:
                break;
            default:
                printf("[!] Pilihan tidak valid.\n");
                break;
        }
    } while (pilihan != 3);
}

// Membaca riwayat pembelian langsung dari riwayat.dat memakai struct (Riwayat_Pembelian.png)
void riwayatPembelianUser(const char username[]) {
    FILE *fp = fopen("riwayat.dat", "rb");
    struct Riwayat r;
    long long totalBelanja = 0;
    int no = 0;

    tampilkanJudul("RIWAYAT PEMBELIAN SAYA");
    if (fp == NULL) {
        printf("  Belum ada riwayat transaksi.\n");
        return;
    }

    while (fread(&r, sizeof(struct Riwayat), 1, fp) == 1) {
        if (bandingkanTanpaCase(r.username, username) == 0) {
            no++;
            totalBelanja = totalBelanja + (long long)r.total;
            printf("  %d. [%s] %s (%d pcs) - Rp ", no, r.tanggal, r.namaProduk, r.jumlah);
            cetakRupiah((long long)r.total);
            printf("\n");
        }
    }
    fclose(fp);

    if (no == 0) {
        printf("  Anda belum memiliki transaksi.\n");
    }
    printf("Total Belanja: Rp ");
    cetakRupiah(totalBelanja);
    printf("\n");
}
