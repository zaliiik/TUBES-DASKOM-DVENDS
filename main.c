// Bagian Anggota 1: Struct Data, Utilitas Input, Rupiah Rekursif, Helper File Biner & Menu Utama

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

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

// Prototipe Bagian Anggota 1
void tampilkanJudul(const char judul[]);
void cetakRupiah(long long angka);
void bacaTeks(char teks[], int ukuran);
int bacaAngka(int *hasil);
int bacaPilihan(int keluar);
int bandingkanTanpaCase(const char a[], const char b[]);
int mengandungKata(const char teks[], const char kunci[]);
int tanggalValid(const char teks[]);
int hitungRecord(const char namaFile[], size_t ukuran);
int cariUserDiFile(const char username[], struct User *hasil);
int cariProdukByIDFile(int idCari, struct Produk *hasil);
struct User *muatSemuaUser(int *jumlah);
struct Produk *muatSemuaProduk(int *jumlah);

// Prototipe Bagian Anggota 2
void registrasiUser();
void loginUser();
void loginAdmin();

int main() {
    int pilihan = 0;

    do {
        tampilkanJudul("GERBANG UTAMA DVends");
        printf("  [1] Registrasi User\n");
        printf("  [2] Login User\n");
        printf("  [3] Login Admin\n");
        printf("  [4] Keluar Program\n");
        printf("Pilih menu (1-4): ");
        pilihan = bacaPilihan(4);

        switch (pilihan) {
            case 1: registrasiUser(); break;
            case 2: loginUser(); break;
            case 3: loginAdmin(); break;
            case 4: printf("\nTerima kasih telah menggunakan DVends.\n"); break;
            default: printf("\n[!] Pilihan tidak valid.\n"); break;
        }
    } while (pilihan != 4);

    return 0;
}

void tampilkanJudul(const char judul[]) {
    printf("\n==================================================\n");
    printf("  DVends - %s\n", judul);
    printf("==================================================\n");
}

// Fungsi rekursif mencetak nominal Rupiah bertitik ribuan
void cetakRupiah(long long angka) {
    int sisa = 0;

    if (angka < 0) {
        printf("-");
        cetakRupiah(-angka);
        return;
    }
    if (angka < 1000) {
        printf("%d", (int)angka);
        return;
    }

    cetakRupiah(angka / 1000);
    sisa = (int)(angka % 1000);
    if (sisa < 10) {
        printf(".00%d", sisa);
    } else if (sisa < 100) {
        printf(".0%d", sisa);
    } else {
        printf(".%d", sisa);
    }
}

// Membaca satu baris string dengan fgets lalu menghapus Enter pakai strcspn
void bacaTeks(char teks[], int ukuran) {
    teks[0] = '\0';
    if (fgets(teks, ukuran, stdin) != NULL) {
        teks[strcspn(teks, "\r\n")] = '\0';
    }
}

// Membaca bilangan bulat dengan scanf lalu membersihkan sisa baris dengan bacaTeks
int bacaAngka(int *hasil) {
    char buang[64];
    int status = scanf("%d", hasil);

    bacaTeks(buang, (int)sizeof(buang));
    if (status != 1) {
        return 0;
    }
    return 1;
}

// Membaca angka pilihan menu dan keluar otomatis bila EOF
int bacaPilihan(int keluar) {
    int angka = 0;
    char buang[64];
    int status = scanf("%d", &angka);

    bacaTeks(buang, (int)sizeof(buang));
    if (status == 1) {
        return angka;
    }
    if (status == EOF) {
        return keluar;
    }
    return 0;
}

// Perbandingan string tidak peka huruf besar/kecil memakai tolower()
int bandingkanTanpaCase(const char a[], const char b[]) {
    int i = 0;
    int c1 = 0;
    int c2 = 0;

    while (a[i] != '\0' && b[i] != '\0') {
        c1 = tolower((unsigned char)a[i]);
        c2 = tolower((unsigned char)b[i]);
        if (c1 != c2) {
            return c1 - c2;
        }
        i++;
    }
    return tolower((unsigned char)a[i]) - tolower((unsigned char)b[i]);
}

int mengandungKata(const char teks[], const char kunci[]) {
    int i, j;
    int pTeks = (int)strlen(teks);
    int pKunci = (int)strlen(kunci);

    if (pKunci == 0 || pKunci > pTeks) {
        return 0;
    }
    for (i = 0; i <= pTeks - pKunci; i++) {
        j = 0;
        while (j < pKunci && tolower((unsigned char)teks[i + j]) == tolower((unsigned char)kunci[j])) {
            j++;
        }
        if (j == pKunci) {
            return 1;
        }
    }
    return 0;
}

// Validasi tanggal format dd-mm-yyyy termasuk batas hari bulan & kabisat
int tanggalValid(const char teks[]) {
    int i, hari, bulan, tahun, maksHari;
    int hariBulan[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if ((int)strlen(teks) != 10 || teks[2] != '-' || teks[5] != '-') {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && (teks[i] < '0' || teks[i] > '9')) {
            return 0;
        }
    }

    hari = (teks[0] - '0') * 10 + (teks[1] - '0');
    bulan = (teks[3] - '0') * 10 + (teks[4] - '0');
    tahun = (teks[6] - '0') * 1000 + (teks[7] - '0') * 100 + (teks[8] - '0') * 10 + (teks[9] - '0');
    if (bulan < 1 || bulan > 12 || tahun < 2000 || tahun > 2100) {
        return 0;
    }

    maksHari = hariBulan[bulan - 1];
    if (bulan == 2 && (tahun % 4 == 0 && (tahun % 100 != 0 || tahun % 400 == 0))) {
        maksHari = 29;
    }
    if (hari < 1 || hari > maksHari) {
        return 0;
    }
    return 1;
}

// Menghitung jumlah record struct pada file biner memakai fread()
int hitungRecord(const char namaFile[], size_t ukuran) {
    FILE *fp = fopen(namaFile, "rb");
    char blok[256];
    int jumlah = 0;

    if (fp == NULL || ukuran == 0 || ukuran > sizeof(blok)) {
        return 0;
    }
    while (fread(blok, ukuran, 1, fp) == 1) {
        jumlah++;
    }
    fclose(fp);
    return jumlah;
}

// Sequential Search satu struct User langsung di user.dat, mengembalikan indeks record
int cariUserDiFile(const char username[], struct User *hasil) {
    FILE *fp = fopen("user.dat", "rb");
    struct User u;
    int indeks = 0;

    if (fp == NULL) {
        return -1;
    }
    while (fread(&u, sizeof(struct User), 1, fp) == 1) {
        if (bandingkanTanpaCase(u.username, username) == 0) {
            if (hasil != NULL) {
                *hasil = u;
            }
            fclose(fp);
            return indeks;
        }
        indeks++;
    }
    fclose(fp);
    return -1;
}

// Sequential Search satu struct Produk langsung di produk.dat berdasarkan ID
int cariProdukByIDFile(int idCari, struct Produk *hasil) {
    FILE *fp = fopen("produk.dat", "rb");
    struct Produk p;
    int indeks = 0;

    if (fp == NULL) {
        return -1;
    }
    while (fread(&p, sizeof(struct Produk), 1, fp) == 1) {
        if (p.id == idCari) {
            if (hasil != NULL) {
                *hasil = p;
            }
            fclose(fp);
            return indeks;
        }
        indeks++;
    }
    fclose(fp);
    return -1;
}

// Memuat seluruh struct User secara dinamis dengan malloc() untuk Binary Search / Sorting
struct User *muatSemuaUser(int *jumlah) {
    FILE *fp = NULL;
    struct User *data = NULL;
    int n = hitungRecord("user.dat", sizeof(struct User));

    *jumlah = 0;
    if (n == 0) {
        return NULL;
    }
    data = (struct User *)malloc((size_t)n * sizeof(struct User));
    if (data == NULL) {
        return NULL;
    }
    fp = fopen("user.dat", "rb");
    if (fp == NULL) {
        free(data);
        return NULL;
    }
    while (*jumlah < n && fread(&data[*jumlah], sizeof(struct User), 1, fp) == 1) {
        *jumlah = *jumlah + 1;
    }
    fclose(fp);
    return data;
}

// Memuat seluruh struct Produk secara dinamis dengan malloc() untuk Sorting / Binary Search
struct Produk *muatSemuaProduk(int *jumlah) {
    FILE *fp = NULL;
    struct Produk *data = NULL;
    int n = hitungRecord("produk.dat", sizeof(struct Produk));

    *jumlah = 0;
    if (n == 0) {
        return NULL;
    }
    data = (struct Produk *)malloc((size_t)n * sizeof(struct Produk));
    if (data == NULL) {
        return NULL;
    }
    fp = fopen("produk.dat", "rb");
    if (fp == NULL) {
        free(data);
        return NULL;
    }
    while (*jumlah < n && fread(&data[*jumlah], sizeof(struct Produk), 1, fp) == 1) {
        *jumlah = *jumlah + 1;
    }
    fclose(fp);
    return data;
}
