// Bagian Anggota 7: Manajemen Akun User (remove/rename) & Laporan Penjualan

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

void tampilkanJudul(const char judul[]);
void cetakRupiah(long long angka);
void bacaTeks(char teks[], int ukuran);
int bacaAngka(int *hasil);
int bacaPilihan(int keluar);
int bandingkanTanpaCase(const char a[], const char b[]);
int mengandungKata(const char teks[], const char kunci[]);

void tampilkanSemuaUserAdmin();
void cariAkunUserAdmin();
void hapusAkunUserAdmin();
void kelolaAkunUserAdmin();
void laporanPenjualanAdmin();

void tampilkanSemuaUserAdmin() {
    FILE *fp = fopen("user.dat", "rb");
    struct User u;
    struct User *ptr = &u;
    int no = 0;

    tampilkanJudul("DAFTAR AKUN USER");
    if (fp == NULL) {
        printf("  Belum ada akun terdaftar.\n");
        return;
    }

    while (fread(&u, sizeof(struct User), 1, fp) == 1) {
        no++;
        printf("  %d. %s (%s) | Saldo: Rp ", no, ptr->nama, ptr->username);
        cetakRupiah((long long)ptr->saldo);
        printf("\n");
    }
    fclose(fp);

    if (no == 0) {
        printf("  Belum ada akun terdaftar.\n");
    }
}

// Sequential Search akun user berdasarkan kata kunci username
void cariAkunUserAdmin() {
    FILE *fp = fopen("user.dat", "rb");
    struct User u;
    char kunci[30];
    int ketemu = 0;

    tampilkanJudul("CARI AKUN USER");
    if (fp == NULL) {
        printf("  Belum ada akun terdaftar.\n");
        return;
    }

    printf("Masukkan kata kunci username: ");
    bacaTeks(kunci, (int)sizeof(kunci));
    while (fread(&u, sizeof(struct User), 1, fp) == 1) {
        if (mengandungKata(u.username, kunci) == 1) {
            ketemu++;
            printf("  %d. %s (%s) | Saldo: Rp ", ketemu, u.nama, u.username);
            cetakRupiah((long long)u.saldo);
            printf("\n");
        }
    }
    fclose(fp);

    if (ketemu == 0) {
        printf("  Username tidak ditemukan.\n");
    }
}

// Menghapus akun user memakai user_2.dat + remove() + rename() (Manajemen_akun_user.png)
void hapusAkunUserAdmin() {
    FILE *fpLama = fopen("user.dat", "rb");
    FILE *fpBaru = NULL;
    struct User u;
    char target[30];
    int konfirmasi = 0;
    int ditemukan = 0;
    int adaSisa = 0;

    tampilkanJudul("HAPUS AKUN USER");
    if (fpLama == NULL) {
        printf("  Belum ada akun terdaftar.\n");
        return;
    }

    while (fread(&u, sizeof(struct User), 1, fpLama) == 1) {
        printf("  - %s (%s) | Saldo: Rp ", u.nama, u.username);
        cetakRupiah((long long)u.saldo);
        printf("\n");
    }
    rewind(fpLama);

    printf("Masukkan username yang ingin dihapus: ");
    bacaTeks(target, (int)sizeof(target));
    while (fread(&u, sizeof(struct User), 1, fpLama) == 1) {
        if (bandingkanTanpaCase(u.username, target) == 0) {
            ditemukan = 1;
            break;
        }
    }
    if (ditemukan == 0) {
        fclose(fpLama);
        printf("[!] Username tidak ditemukan.\n");
        return;
    }

    if (u.saldo > 0) {
        printf("[PERINGATAN] Akun masih memiliki saldo Rp ");
        cetakRupiah((long long)u.saldo);
        printf("!\n");
    }
    printf("Yakin hapus akun %s? (1. Ya / 2. Batal): ", u.username);
    if (bacaAngka(&konfirmasi) == 0 || konfirmasi != 1) {
        fclose(fpLama);
        printf("Penghapusan dibatalkan.\n");
        return;
    }

    rewind(fpLama);
    fpBaru = fopen("user_2.dat", "wb");
    if (fpBaru == NULL) {
        fclose(fpLama);
        return;
    }
    while (fread(&u, sizeof(struct User), 1, fpLama) == 1) {
        if (bandingkanTanpaCase(u.username, target) != 0) {
            fwrite(&u, sizeof(struct User), 1, fpBaru);
            adaSisa = 1;
        }
    }
    fclose(fpLama);
    fclose(fpBaru);

    remove("user.dat");
    if (adaSisa == 1) {
        rename("user_2.dat", "user.dat");
    } else {
        remove("user_2.dat");
    }
    printf("Akun berhasil dihapus dari user.dat.\n");
}

void kelolaAkunUserAdmin() {
    int pilihan = 0;

    do {
        tampilkanJudul("MANAJEMEN AKUN USER");
        printf("  [1] Lihat Semua Akun User\n");
        printf("  [2] Cari Akun User\n");
        printf("  [3] Hapus Akun User\n");
        printf("  [4] Kembali\n");
        printf("Pilih menu (1-4): ");
        pilihan = bacaPilihan(4);

        switch (pilihan) {
            case 1: tampilkanSemuaUserAdmin(); break;
            case 2: cariAkunUserAdmin(); break;
            case 3: hapusAkunUserAdmin(); break;
            case 4: break;
            default: printf("[!] Pilihan tidak valid.\n"); break;
        }
    } while (pilihan != 4);
}

// Laporan penjualan & total pendapatan langsung dari riwayat.dat (Riwayat_Pembelian.png)
void laporanPenjualanAdmin() {
    FILE *fp = fopen("riwayat.dat", "rb");
    struct Riwayat r;
    long long totalPendapatan = 0;
    int no = 0;

    tampilkanJudul("LAPORAN PENJUALAN & RIWAYAT");
    if (fp == NULL) {
        printf("  Belum ada transaksi tercatat.\n");
        return;
    }

    while (fread(&r, sizeof(struct Riwayat), 1, fp) == 1) {
        no++;
        totalPendapatan = totalPendapatan + (long long)r.total;
        printf("  %d. %s (%s) | %s | %s (%d pcs) | Rp ",
               no, r.namaUser, r.username, r.tanggal, r.namaProduk, r.jumlah);
        cetakRupiah((long long)r.total);
        printf("\n");
    }
    fclose(fp);

    printf("--------------------------------------------------\n");
    printf("Total Transaksi  : %d\n", no);
    printf("Total Pendapatan : Rp ");
    cetakRupiah(totalPendapatan);
    printf(" ($ %.2f)\n", (double)totalPendapatan / 18390.0);
}
