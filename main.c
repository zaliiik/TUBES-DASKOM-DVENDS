// Bagian Anggota 1: Struct Data, Utilitas LCD, Format Rupiah, File Biner (.dat) & Menu Utama

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define FILE_USER    "user.dat"
#define FILE_PRODUK  "produk.dat"
#define FILE_RIWAYAT "riwayat.dat"

#define MAKS_USER      100
#define MAKS_PRODUK    100
#define MAKS_KERANJANG 10
#define MAKS_RIWAYAT   500

#define MAKS_HARGA 500000
#define MAKS_STOK  200
#define MAKS_SALDO 100000000
#define MAKS_TUNAI 1000000000

#define ADMIN_USER "admin"
#define ADMIN_PASS "admin123"
#define KURS_USD   18392.0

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

void registrasiUser();
void loginUser();
void loginAdmin();

// Mencetak garis pembatas tebal untuk bingkai LCD virtual
void tampilkanGarisBatas() {
    printf("============================================================\n");
}

// Mencetak garis pembatas tipis untuk pemisah antar bagian layar
void tampilkanGarisTipis() {
    printf("------------------------------------------------------------\n");
}

// Membersihkan layar terminal lalu menampilkan judul halaman LCD
void tampilkanHeader(char judul[]) {
    system("cls");
    tampilkanGarisBatas();
    printf("             DVends - DIGITAL VENDING MACHINE\n");
    tampilkanGarisTipis();
    printf("  MENU : %s\n", judul);
    tampilkanGarisBatas();
}

// Mencetak angka nominal Rupiah dengan titik ribuan (contoh 30000 -> 30.000)
void cetakRupiah(int angka) {
    int grup[4];
    int jumlahGrup = 0;
    int i;

    if (angka < 0) {
        printf("-");
        angka = -angka;
    }

    if (angka == 0) {
        printf("0");
        return;
    }

    while (angka > 0) {
        grup[jumlahGrup] = angka % 1000;
        angka = angka / 1000;
        jumlahGrup++;
    }

    for (i = jumlahGrup - 1; i >= 0; i--) {
        if (i == jumlahGrup - 1) {
            printf("%d", grup[i]);
        } else if (grup[i] < 10) {
            printf(".00%d", grup[i]);
        } else if (grup[i] < 100) {
            printf(".0%d", grup[i]);
        } else {
            printf(".%d", grup[i]);
        }
    }
}

// Membaca satu baris teks dengan aman; jika melebihi ukuran buffer sisa baris dibuang
bool bacaBarisAman(char teks[], int ukuran) {
    char buang[64];
    bool adaNewline = false;
    int i;

    if (fgets(teks, ukuran, stdin) == NULL) {
        teks[0] = '\0';
        return false;
    }

    for (i = 0; teks[i] != '\0'; i++) {
        if (teks[i] == '\n') {
            adaNewline = true;
        }
    }

    if (adaNewline == false) {
        while (fgets(buang, sizeof(buang), stdin) != NULL) {
            for (i = 0; buang[i] != '\0'; i++) {
                if (buang[i] == '\n') {
                    adaNewline = true;
                }
            }
            if (adaNewline == true) {
                teks[0] = '\0';
                return false;
            }
        }
        teks[0] = '\0';
        return false;
    }

    teks[strcspn(teks, "\n")] = '\0';
    return true;
}

// Membaca angka pilihan menu dan membersihkan sisa baris agar input huruf tidak loop
int bacaPilihanMenu(int nilaiKeluar) {
    int angka = 0;
    int status = 0;
    char buang[64];

    status = scanf("%d", &angka);
    if (status == EOF) {
        return nilaiKeluar;
    }
    if (status != 1) {
        bacaBarisAman(buang, sizeof(buang));
        return 0;
    }
    bacaBarisAman(buang, sizeof(buang));
    return angka;
}

// Mengecek apakah teks kosong atau hanya berisi spasi dan tab
bool teksKosong(char teks[]) {
    int i;

    for (i = 0; teks[i] != '\0'; i++) {
        if (teks[i] != ' ' && teks[i] != '\t') {
            return false;
        }
    }
    return true;
}

// Mengecek apakah teks mengandung spasi atau tab
bool cekTeksMengandungSpasi(char teks[]) {
    int i;

    for (i = 0; teks[i] != '\0'; i++) {
        if (teks[i] == ' ' || teks[i] == '\t') {
            return true;
        }
    }
    return false;
}

// Mengubah huruf kapital ASCII menjadi huruf kecil tanpa library tambahan
char ubahKeHurufKecil(char huruf) {
    if (huruf >= 'A' && huruf <= 'Z') {
        return huruf + 32;
    }
    return huruf;
}

// Pencarian substring tidak peka huruf besar/kecil
bool mengandungTeks(char teks[], char kunci[]) {
    int i;
    int j;
    int panjangTeks = 0;
    int panjangKunci = 0;

    panjangTeks = strlen(teks);
    panjangKunci = strlen(kunci);

    if (panjangKunci == 0) {
        return false;
    }

    for (i = 0; i <= panjangTeks - panjangKunci; i++) {
        j = 0;
        while (j < panjangKunci && ubahKeHurufKecil(teks[i + j]) == ubahKeHurufKecil(kunci[j])) {
            j++;
        }
        if (j == panjangKunci) {
            return true;
        }
    }
    return false;
}

// Memvalidasi format tanggal dd-mm-yyyy secara manual
bool tanggalValid(char teks[]) {
    int i;
    int hari = 0;
    int bulan = 0;
    int tahun = 0;

    if (strlen(teks) != 10) {
        return false;
    }
    if (teks[2] != '-' || teks[5] != '-') {
        return false;
    }

    for (i = 0; i < 10; i++) {
        if (i != 2 && i != 5) {
            if (teks[i] < '0' || teks[i] > '9') {
                return false;
            }
        }
    }

    hari = (teks[0] - '0') * 10 + (teks[1] - '0');
    bulan = (teks[3] - '0') * 10 + (teks[4] - '0');
    tahun = (teks[6] - '0') * 1000 + (teks[7] - '0') * 100 + (teks[8] - '0') * 10 + (teks[9] - '0');

    if (hari < 1 || hari > 31 || bulan < 1 || bulan > 12 || tahun < 2000 || tahun > 2100) {
        return false;
    }
    return true;
}

// Menyalin isi file biner lama ke file cadangan (.bak) sebelum ditimpa
void cadangkanFile(char namaAsli[], char namaCadangan[]) {
    FILE *sumber = NULL;
    FILE *tujuan = NULL;
    char buffer[256];
    int terbaca = 0;

    sumber = fopen(namaAsli, "rb");
    if (sumber == NULL) {
        return;
    }

    tujuan = fopen(namaCadangan, "wb");
    if (tujuan == NULL) {
        fclose(sumber);
        return;
    }

    terbaca = fread(buffer, sizeof(char), sizeof(buffer), sumber);
    while (terbaca > 0) {
        fwrite(buffer, sizeof(char), terbaca, tujuan);
        terbaca = fread(buffer, sizeof(char), sizeof(buffer), sumber);
    }

    fclose(tujuan);
    fclose(sumber);
}

// Membaca seluruh data struct User dari file biner user.dat (sesuai modul fread == 1)
int bacaUser(struct User daftarUser[]) {
    FILE *fp = NULL;
    struct User temp;
    int jumlahUser = 0;

    fp = fopen(FILE_USER, "rb");
    if (fp == NULL) {
        return 0;
    }

    while (jumlahUser < MAKS_USER && fread(&temp, sizeof(struct User), 1, fp) == 1) {
        daftarUser[jumlahUser] = temp;
        jumlahUser++;
    }

    fclose(fp);
    return jumlahUser;
}

// Menyimpan seluruh data struct User ke file biner user.dat
void simpanUser(struct User daftarUser[], int jumlahUser) {
    FILE *fp = NULL;
    int i;

    cadangkanFile(FILE_USER, "user.dat.bak");
    fp = fopen(FILE_USER, "wb");
    if (fp == NULL) {
        printf("Gagal membuka file %s.\n", FILE_USER);
        return;
    }

    for (i = 0; i < jumlahUser; i++) {
        fwrite(&daftarUser[i], sizeof(struct User), 1, fp);
    }
    fclose(fp);
}

// Sequential Search untuk mencari indeks akun berdasarkan username
int cariIndeksUserByUsername(struct User daftarUser[], int jumlahUser, char username[]) {
    int i;

    for (i = 0; i < jumlahUser; i++) {
        if (strcmp(daftarUser[i].username, username) == 0) {
            return i;
        }
    }
    return -1;
}

// Membaca seluruh data struct Produk dari file biner produk.dat
int bacaProduk(struct Produk daftarProduk[]) {
    FILE *fp = NULL;
    struct Produk temp;
    int jumlahProduk = 0;

    fp = fopen(FILE_PRODUK, "rb");
    if (fp == NULL) {
        return 0;
    }

    while (jumlahProduk < MAKS_PRODUK && fread(&temp, sizeof(struct Produk), 1, fp) == 1) {
        daftarProduk[jumlahProduk] = temp;
        jumlahProduk++;
    }

    fclose(fp);
    return jumlahProduk;
}

// Menyimpan seluruh data struct Produk ke file biner produk.dat
void simpanProduk(struct Produk daftarProduk[], int jumlahProduk) {
    FILE *fp = NULL;
    int i;

    cadangkanFile(FILE_PRODUK, "produk.dat.bak");
    fp = fopen(FILE_PRODUK, "wb");
    if (fp == NULL) {
        printf("Gagal membuka file %s.\n", FILE_PRODUK);
        return;
    }

    for (i = 0; i < jumlahProduk; i++) {
        fwrite(&daftarProduk[i], sizeof(struct Produk), 1, fp);
    }
    fclose(fp);
}

// Membaca seluruh data struct Riwayat dari file biner riwayat.dat
int bacaRiwayat(struct Riwayat riwayat[]) {
    FILE *fp = NULL;
    struct Riwayat temp;
    int jumlahRiwayat = 0;

    fp = fopen(FILE_RIWAYAT, "rb");
    if (fp == NULL) {
        return 0;
    }

    while (jumlahRiwayat < MAKS_RIWAYAT && fread(&temp, sizeof(struct Riwayat), 1, fp) == 1) {
        riwayat[jumlahRiwayat] = temp;
        jumlahRiwayat++;
    }

    fclose(fp);
    return jumlahRiwayat;
}

// Menyimpan seluruh data struct Riwayat ke file biner riwayat.dat
void simpanRiwayat(struct Riwayat riwayat[], int jumlahRiwayat) {
    FILE *fp = NULL;
    int i;

    cadangkanFile(FILE_RIWAYAT, "riwayat.dat.bak");
    fp = fopen(FILE_RIWAYAT, "wb");
    if (fp == NULL) {
        printf("Gagal membuka file %s.\n", FILE_RIWAYAT);
        return;
    }

    for (i = 0; i < jumlahRiwayat; i++) {
        fwrite(&riwayat[i], sizeof(struct Riwayat), 1, fp);
    }
    fclose(fp);
}

// Menampilkan ringkasan singkat jumlah data di mesin pada layar utama
void tampilkanStatusRingkasMesin() {
    struct User daftarUser[MAKS_USER];
    struct Produk daftarProduk[MAKS_PRODUK];
    struct Riwayat riwayat[MAKS_RIWAYAT];
    int jumlahUser = 0;
    int jumlahProduk = 0;
    int jumlahRiwayat = 0;

    jumlahUser = bacaUser(daftarUser);
    jumlahProduk = bacaProduk(daftarProduk);
    jumlahRiwayat = bacaRiwayat(riwayat);

    printf("  User Terdaftar : %d | Produk : %d | Transaksi : %d\n",
           jumlahUser, jumlahProduk, jumlahRiwayat);
    tampilkanGarisBatas();
}

int main() {
    int pilihan = 0;

    do {
        pilihan = 0;
        tampilkanHeader("GERBANG UTAMA");
        tampilkanStatusRingkasMesin();

        printf("\nPILIHAN MENU UTAMA:\n");
        printf("  [1] Registrasi User Baru\n");
        printf("  [2] Login User (Pembeli)\n");
        printf("  [3] Login Admin (Pengelola)\n");
        printf("  [4] Keluar Program\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-4): ");
        pilihan = bacaPilihanMenu(4);

        if (pilihan == 1) {
            registrasiUser();
        } else if (pilihan == 2) {
            loginUser();
        } else if (pilihan == 3) {
            loginAdmin();
        } else if (pilihan == 4) {
            tampilkanHeader("MESIN DIMATIKAN");
            printf("Terima kasih telah menggunakan DVends.\n");
            tampilkanGarisBatas();
        } else {
            printf("\n[!] Pilihan tidak valid. Masukkan angka 1 sampai 4.\n");
            system("pause");
        }
    } while (pilihan != 4);

    return 0;
}
