// DVends - Digital Vending Machine System
// Program Konsol Satu File (Struct & File Biner .dat)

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

// Bagian Anggota 1: Struct Data, Utilitas LCD, Format Rupiah, File Biner (.dat) & Menu Utama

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

// Bagian Anggota 4: Katalog Produk (Sorting & Searching) & Keranjang Belanja

// Bubble Sort mengurutkan struct Produk berdasarkan nama A-Z
void urutkanProdukNamaAsc(struct Produk daftarProduk[], int jumlahProduk) {
    int i, j;
    struct Produk temp;

    for (i = 0; i < jumlahProduk - 1; i++) {
        for (j = 0; j < jumlahProduk - 1 - i; j++) {
            if (strcmp(daftarProduk[j].nama, daftarProduk[j + 1].nama) > 0) {
                temp = daftarProduk[j];
                daftarProduk[j] = daftarProduk[j + 1];
                daftarProduk[j + 1] = temp;
            }
        }
    }
}

// Bubble Sort mengurutkan struct Produk berdasarkan harga termurah ke termahal
void urutkanProdukHargaAsc(struct Produk daftarProduk[], int jumlahProduk) {
    int i, j;
    struct Produk temp;

    for (i = 0; i < jumlahProduk - 1; i++) {
        for (j = 0; j < jumlahProduk - 1 - i; j++) {
            if (daftarProduk[j].harga > daftarProduk[j + 1].harga) {
                temp = daftarProduk[j];
                daftarProduk[j] = daftarProduk[j + 1];
                daftarProduk[j + 1] = temp;
            }
        }
    }
}

// Bubble Sort mengurutkan struct Produk berdasarkan stok terbanyak ke tersedikit
void urutkanProdukStokDesc(struct Produk daftarProduk[], int jumlahProduk) {
    int i, j;
    struct Produk temp;

    for (i = 0; i < jumlahProduk - 1; i++) {
        for (j = 0; j < jumlahProduk - 1 - i; j++) {
            if (daftarProduk[j].stok < daftarProduk[j + 1].stok) {
                temp = daftarProduk[j];
                daftarProduk[j] = daftarProduk[j + 1];
                daftarProduk[j + 1] = temp;
            }
        }
    }
}

void tampilkanDaftarProduk(struct Produk daftarProduk[], int jumlahProduk, char keterangan[]) {
    int i;

    tampilkanHeader("KATALOG PRODUK DVends");
    printf("  Urutan : %s (%d produk)\n", keterangan, jumlahProduk);
    tampilkanGarisBatas();

    for (i = 0; i < jumlahProduk; i++) {
        printf("  %d. [ID %d] %s (%s)\n", i + 1, daftarProduk[i].id, daftarProduk[i].nama, daftarProduk[i].kategori);
        printf("     Harga: Rp ");
        cetakRupiah(daftarProduk[i].harga);
        printf(" | Stok: %d pcs\n", daftarProduk[i].stok);
        tampilkanGarisTipis();
    }
}

// Sequential Search produk berdasarkan kata kunci nama (tidak peka huruf besar/kecil)
void cariProdukBerdasarkanNamaUser(struct Produk daftarProduk[], int jumlahProduk) {
    char kataKunci[50];
    bool ditemukan = false;
    int nomor = 0;
    int i;

    tampilkanHeader("CARI PRODUK BERDASARKAN NAMA");
    printf("Masukkan kata kunci nama (contoh: Coca Cola): ");
    if (bacaBarisAman(kataKunci, sizeof(kataKunci)) == false) {
        printf("\n[!] Kata kunci terlalu panjang (maks 49 karakter).\n");
        system("pause");
        return;
    }

    if (teksKosong(kataKunci) == true) {
        printf("\n[!] Kata kunci pencarian tidak boleh kosong.\n");
        system("pause");
        return;
    }

    printf("\nHasil pencarian \"%s\":\n", kataKunci);
    tampilkanGarisTipis();

    for (i = 0; i < jumlahProduk; i++) {
        if (mengandungTeks(daftarProduk[i].nama, kataKunci) == true) {
            ditemukan = true;
            nomor++;
            printf("  %d. [ID %d] %s (%s) | Rp ", nomor, daftarProduk[i].id, daftarProduk[i].nama, daftarProduk[i].kategori);
            cetakRupiah(daftarProduk[i].harga);
            printf(" | Stok: %d pcs\n", daftarProduk[i].stok);
        }
    }

    if (ditemukan == false) {
        printf("  Tidak ada produk yang cocok.\n");
    }
    tampilkanGarisBatas();
    system("pause");
}

void lihatDanCariProduk() {
    struct Produk daftarProduk[MAKS_PRODUK];
    int jumlahProduk = 0;
    int pilihan = 0;

    do {
        jumlahProduk = bacaProduk(daftarProduk);
        tampilkanHeader("LIHAT & CARI PRODUK");

        if (jumlahProduk == 0) {
            printf("\n[!] Katalog produk masih kosong.\n");
            system("pause");
            return;
        }

        printf("  [1] Tampilkan Semua Produk (Urut Nama A-Z)\n");
        printf("  [2] Tampilkan Semua Produk (Urut Harga Termurah)\n");
        printf("  [3] Tampilkan Semua Produk (Urut Stok Terbanyak)\n");
        printf("  [4] Cari Produk Berdasarkan Nama\n");
        printf("  [5] Kembali\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-5): ");
        pilihan = bacaPilihanMenu(5);

        if (pilihan == 1) {
            urutkanProdukNamaAsc(daftarProduk, jumlahProduk);
            tampilkanDaftarProduk(daftarProduk, jumlahProduk, "Nama A-Z");
            system("pause");
        } else if (pilihan == 2) {
            urutkanProdukHargaAsc(daftarProduk, jumlahProduk);
            tampilkanDaftarProduk(daftarProduk, jumlahProduk, "Harga Termurah");
            system("pause");
        } else if (pilihan == 3) {
            urutkanProdukStokDesc(daftarProduk, jumlahProduk);
            tampilkanDaftarProduk(daftarProduk, jumlahProduk, "Stok Terbanyak");
            system("pause");
        } else if (pilihan == 4) {
            cariProdukBerdasarkanNamaUser(daftarProduk, jumlahProduk);
        } else if (pilihan != 5) {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihan != 5);
}

// Sequential Search posisi indeks produk berdasarkan ID
int cariIndeksProdukByID(struct Produk daftarProduk[], int jumlahProduk, int idCari) {
    int i;

    for (i = 0; i < jumlahProduk; i++) {
        if (daftarProduk[i].id == idCari) {
            return i;
        }
    }
    return -1;
}

// Menghitung total sementara seluruh item di keranjang
int hitungTotalKeranjang(struct Keranjang keranjang[], int jumlahKeranjang, struct Produk daftarProduk[], int jumlahProduk) {
    int totalSementara = 0;
    int indeks = -1;
    int i;

    for (i = 0; i < jumlahKeranjang; i++) {
        indeks = cariIndeksProdukByID(daftarProduk, jumlahProduk, keranjang[i].idProduk);
        if (indeks != -1) {
            totalSementara = totalSementara + (daftarProduk[indeks].harga * keranjang[i].jumlah);
        }
    }
    return totalSementara;
}

void tampilkanKeranjangLCD(struct Keranjang keranjang[], int jumlahKeranjang, struct Produk daftarProduk[], int jumlahProduk) {
    int i;
    int indeks = -1;
    int subtotal = 0;
    int totalSementara = 0;

    if (jumlahKeranjang == 0) {
        printf("  Keranjang belanja masih kosong.\n");
        tampilkanGarisBatas();
        return;
    }

    for (i = 0; i < jumlahKeranjang; i++) {
        indeks = cariIndeksProdukByID(daftarProduk, jumlahProduk, keranjang[i].idProduk);
        if (indeks != -1) {
            subtotal = daftarProduk[indeks].harga * keranjang[i].jumlah;
            printf("  %d. [ID %d] %s x %d pcs = Rp ", i + 1, keranjang[i].idProduk, daftarProduk[indeks].nama, keranjang[i].jumlah);
            cetakRupiah(subtotal);
            printf("\n");
        }
    }
    totalSementara = hitungTotalKeranjang(keranjang, jumlahKeranjang, daftarProduk, jumlahProduk);
    tampilkanGarisTipis();
    printf("  Total Sementara : Rp ");
    cetakRupiah(totalSementara);
    printf("\n");
    tampilkanGarisBatas();
}

void tambahItemKeranjang(struct Keranjang keranjang[], int *jumlahKeranjang) {
    struct Produk daftarProduk[MAKS_PRODUK];
    int jumlahProduk = 0;
    int idPilih = 0;
    int jumlah = 0;
    int indeks = -1;
    int idxKeranjang = -1;
    int i;

    tampilkanHeader("TAMBAH ITEM KE KERANJANG");
    jumlahProduk = bacaProduk(daftarProduk);

    if (jumlahProduk == 0) {
        printf("\n[!] Katalog produk kosong.\n");
        system("pause");
        return;
    }

    for (i = 0; i < jumlahProduk; i++) {
        printf("  [ID %d] %s | Rp ", daftarProduk[i].id, daftarProduk[i].nama);
        cetakRupiah(daftarProduk[i].harga);
        printf(" | Stok: %d pcs\n", daftarProduk[i].stok);
    }
    tampilkanGarisTipis();

    printf("Masukkan ID Produk : ");
    scanf("%d", &idPilih);

    indeks = cariIndeksProdukByID(daftarProduk, jumlahProduk, idPilih);
    if (indeks == -1) {
        printf("\n[!] ID produk tidak ditemukan.\n");
        system("pause");
        return;
    }

    if (daftarProduk[indeks].stok <= 0) {
        printf("\n[!] Stok produk habis.\n");
        system("pause");
        return;
    }

    printf("Masukkan jumlah beli (stok %d): ", daftarProduk[indeks].stok);
    scanf("%d", &jumlah);

    if (jumlah <= 0 || jumlah > daftarProduk[indeks].stok) {
        printf("\n[!] Jumlah beli tidak valid.\n");
        system("pause");
        return;
    }

    for (i = 0; i < *jumlahKeranjang; i++) {
        if (keranjang[i].idProduk == idPilih) {
            idxKeranjang = i;
        }
    }

    if (idxKeranjang != -1) {
        if (keranjang[idxKeranjang].jumlah + jumlah > daftarProduk[indeks].stok) {
            printf("\n[!] Total di keranjang melebihi stok.\n");
            system("pause");
            return;
        }
        keranjang[idxKeranjang].jumlah = keranjang[idxKeranjang].jumlah + jumlah;
        keranjang[idxKeranjang].indeks = indeks;
        printf("\nJumlah item di keranjang berhasil ditambah.\n");
        system("pause");
        return;
    }

    if (*jumlahKeranjang >= MAKS_KERANJANG) {
        printf("\n[!] Keranjang sudah penuh (maks %d jenis item).\n", MAKS_KERANJANG);
        system("pause");
        return;
    }

    keranjang[*jumlahKeranjang].idProduk = idPilih;
    keranjang[*jumlahKeranjang].indeks = indeks;
    keranjang[*jumlahKeranjang].jumlah = jumlah;
    *jumlahKeranjang = *jumlahKeranjang + 1;
    printf("\nProduk berhasil ditambahkan ke keranjang.\n");
    system("pause");
}

void ubahJumlahKeranjang(struct Keranjang keranjang[], int jumlahKeranjang) {
    struct Produk daftarProduk[MAKS_PRODUK];
    int jumlahProduk = 0;
    int idPilih = 0;
    int jumlahBaru = 0;
    int idxKeranjang = -1;
    int indeks = -1;
    int i;

    if (jumlahKeranjang == 0) {
        printf("\n[!] Keranjang masih kosong.\n");
        system("pause");
        return;
    }

    jumlahProduk = bacaProduk(daftarProduk);
    printf("Masukkan ID Produk yang ingin diubah jumlahnya: ");
    scanf("%d", &idPilih);

    for (i = 0; i < jumlahKeranjang; i++) {
        if (keranjang[i].idProduk == idPilih) {
            idxKeranjang = i;
        }
    }

    if (idxKeranjang == -1) {
        printf("\n[!] Produk tidak ada di keranjang.\n");
        system("pause");
        return;
    }

    indeks = cariIndeksProdukByID(daftarProduk, jumlahProduk, idPilih);
    if (indeks == -1) {
        printf("\n[!] Produk tidak ditemukan di katalog.\n");
        system("pause");
        return;
    }

    printf("Masukkan jumlah baru (1 - %d): ", daftarProduk[indeks].stok);
    scanf("%d", &jumlahBaru);

    if (jumlahBaru <= 0 || jumlahBaru > daftarProduk[indeks].stok) {
        printf("\n[!] Jumlah tidak valid.\n");
        system("pause");
        return;
    }

    keranjang[idxKeranjang].jumlah = jumlahBaru;
    keranjang[idxKeranjang].indeks = indeks;
    printf("\nJumlah item berhasil diubah.\n");
    system("pause");
}

void hapusItemKeranjang(struct Keranjang keranjang[], int *jumlahKeranjang) {
    int idPilih = 0;
    int idxHapus = -1;
    int i;

    if (*jumlahKeranjang == 0) {
        printf("\n[!] Keranjang masih kosong.\n");
        system("pause");
        return;
    }

    printf("Masukkan ID Produk yang ingin dihapus dari keranjang: ");
    scanf("%d", &idPilih);

    for (i = 0; i < *jumlahKeranjang; i++) {
        if (keranjang[i].idProduk == idPilih) {
            idxHapus = i;
        }
    }

    if (idxHapus == -1) {
        printf("\n[!] Produk tidak ditemukan di keranjang.\n");
        system("pause");
        return;
    }

    for (i = idxHapus; i < *jumlahKeranjang - 1; i++) {
        keranjang[i] = keranjang[i + 1];
    }
    *jumlahKeranjang = *jumlahKeranjang - 1;
    printf("\nItem berhasil dihapus dari keranjang.\n");
    system("pause");
}

void menuKeranjangBelanja(struct Keranjang keranjang[], int *jumlahKeranjang, int *totalSementara) {
    struct Produk daftarProduk[MAKS_PRODUK];
    int jumlahProduk = 0;
    int pilihan = 0;

    do {
        jumlahProduk = bacaProduk(daftarProduk);
        *totalSementara = hitungTotalKeranjang(keranjang, *jumlahKeranjang, daftarProduk, jumlahProduk);
        tampilkanHeader("KERANJANG BELANJA");
        tampilkanKeranjangLCD(keranjang, *jumlahKeranjang, daftarProduk, jumlahProduk);

        printf("\nPILIHAN KERANJANG:\n");
        printf("  [1] Tambah Item\n");
        printf("  [2] Ubah Jumlah Item\n");
        printf("  [3] Hapus Item\n");
        printf("  [4] Kembali\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-4): ");
        pilihan = bacaPilihanMenu(4);

        if (pilihan == 1) {
            tambahItemKeranjang(keranjang, jumlahKeranjang);
        } else if (pilihan == 2) {
            ubahJumlahKeranjang(keranjang, *jumlahKeranjang);
        } else if (pilihan == 3) {
            hapusItemKeranjang(keranjang, jumlahKeranjang);
        } else if (pilihan != 4) {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihan != 4);
}

// Bagian Anggota 5: Checkout, Struk, Konversi Mata Uang & Riwayat Pembelian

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

// Bagian Anggota 3: Menu Belanja User & Kelola Akun

void lihatDetailAkunUser(char username[]) {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;
    int indeks = -1;
    float saldoUSD = 0.0;

    tampilkanHeader("DETAIL AKUN PEMBELI");
    jumlahUser = bacaUser(daftarUser);
    indeks = cariIndeksUserByUsername(daftarUser, jumlahUser, username);

    if (indeks == -1) {
        printf("\n[!] Akun tidak ditemukan di file user.dat.\n");
        system("pause");
        return;
    }

    saldoUSD = (float)daftarUser[indeks].saldo / KURS_USD;
    printf("Nama Lengkap : %s\n", daftarUser[indeks].nama);
    printf("Username     : %s\n", daftarUser[indeks].username);
    printf("Saldo Akun   : Rp ");
    cetakRupiah(daftarUser[indeks].saldo);
    printf(" ($ %f)\n", saldoUSD);
    tampilkanGarisBatas();
    system("pause");
}

void lihatSaldoUser(char username[]) {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;
    int indeks = -1;
    float saldoUSD = 0.0;

    tampilkanHeader("SALDO AKUN PEMBELI");
    jumlahUser = bacaUser(daftarUser);
    indeks = cariIndeksUserByUsername(daftarUser, jumlahUser, username);

    if (indeks == -1) {
        printf("\n[!] Akun tidak ditemukan.\n");
        system("pause");
        return;
    }

    saldoUSD = (float)daftarUser[indeks].saldo / KURS_USD;
    printf("Pemilik Akun : %s\n", daftarUser[indeks].nama);
    printf("Saldo Rupiah : Rp ");
    cetakRupiah(daftarUser[indeks].saldo);
    printf("\n");
    printf("Estimasi USD : $ %f\n", saldoUSD);
    printf("Kurs Patokan : 1 USD = Rp ");
    cetakRupiah((int)KURS_USD);
    printf("\n");
    tampilkanGarisBatas();
    system("pause");
}

void ubahPasswordUser(char username[]) {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;
    int indeks = -1;

    char passwordLama[30];
    char passwordBaru[30];
    char konf_password[30];

    tampilkanHeader("UBAH PASSWORD AKUN");
    jumlahUser = bacaUser(daftarUser);
    indeks = cariIndeksUserByUsername(daftarUser, jumlahUser, username);

    if (indeks == -1) {
        printf("\n[!] Akun tidak ditemukan.\n");
        system("pause");
        return;
    }

    printf("Masukkan password lama : ");
    if (bacaBarisAman(passwordLama, sizeof(passwordLama)) == false ||
        teksKosong(passwordLama) == true || cekTeksMengandungSpasi(passwordLama) == true) {
        printf("\n[!] Input password tidak valid (maks 29 karakter, tanpa spasi).\n");
        system("pause");
        return;
    }

    if (strcmp(daftarUser[indeks].password, passwordLama) != 0) {
        printf("\n[!] Password lama salah. Password tidak diubah.\n");
        system("pause");
        return;
    }

    printf("Masukkan password baru (tanpa spasi): ");
    if (bacaBarisAman(passwordBaru, sizeof(passwordBaru)) == false ||
        teksKosong(passwordBaru) == true || cekTeksMengandungSpasi(passwordBaru) == true) {
        printf("\n[!] Password baru tidak valid (maks 29 karakter, tanpa spasi).\n");
        system("pause");
        return;
    }

    printf("Ulangi password baru                : ");
    if (bacaBarisAman(konf_password, sizeof(konf_password)) == false ||
        teksKosong(konf_password) == true || cekTeksMengandungSpasi(konf_password) == true) {
        printf("\n[!] Konfirmasi password tidak valid (maks 29 karakter, tanpa spasi).\n");
        system("pause");
        return;
    }

    if (strcmp(passwordBaru, konf_password) != 0) {
        printf("\n[!] Konfirmasi password tidak sama.\n");
        system("pause");
        return;
    }

    strcpy(daftarUser[indeks].password, passwordBaru);
    simpanUser(daftarUser, jumlahUser);
    printf("\nPassword berhasil diperbarui dan disimpan ke user.dat.\n");
    system("pause");
}

void topUpSaldoUser(char username[]) {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;
    int indeks = -1;

    int pilihanNominal = 0;
    int nominal = 0;
    int saldo = 0;
    int konfirmasi = 0;

    tampilkanHeader("TOP-UP SALDO AKUN");
    jumlahUser = bacaUser(daftarUser);
    indeks = cariIndeksUserByUsername(daftarUser, jumlahUser, username);

    if (indeks == -1) {
        printf("\n[!] Akun tidak ditemukan.\n");
        system("pause");
        return;
    }

    saldo = daftarUser[indeks].saldo;
    printf("Saldo saat ini : Rp ");
    cetakRupiah(saldo);
    printf("\n\nPILIH NOMINAL TOP-UP:\n");
    printf("  [1] Paket Rp 10.000\n");
    printf("  [2] Paket Rp 20.000\n");
    printf("  [3] Paket Rp 50.000\n");
    printf("  [4] Paket Rp 100.000\n");
    printf("  [5] Input Nominal Manual\n");
    printf("  [6] Batal\n");
    printf("Pilih paket (1-6): ");
    scanf("%d", &pilihanNominal);

    if (pilihanNominal == 1) {
        nominal = 10000;
    } else if (pilihanNominal == 2) {
        nominal = 20000;
    } else if (pilihanNominal == 3) {
        nominal = 50000;
    } else if (pilihanNominal == 4) {
        nominal = 100000;
    } else if (pilihanNominal == 5) {
        printf("Masukkan nominal top-up (Rp): ");
        scanf("%d", &nominal);
    } else {
        printf("\nTop-up dibatalkan.\n");
        system("pause");
        return;
    }

    if (nominal <= 0 || nominal > MAKS_SALDO || saldo > MAKS_SALDO - nominal) {
        printf("\n[!] Nominal tidak valid atau melebihi batas saldo (Rp 100.000.000).\n");
        system("pause");
        return;
    }

    printf("\nTambah saldo sebesar Rp ");
    cetakRupiah(nominal);
    printf("? (1. Ya / 2. Batal): ");
    scanf("%d", &konfirmasi);
    if (konfirmasi != 1) {
        printf("\nTop-up dibatalkan.\n");
        system("pause");
        return;
    }

    saldo = saldo + nominal;
    daftarUser[indeks].saldo = saldo;
    simpanUser(daftarUser, jumlahUser);
    printf("\nTop-up berhasil! Saldo terbaru: Rp ");
    cetakRupiah(saldo);
    printf("\n");
    system("pause");
}

void kelolaAkunUser(char username[]) {
    int pilihan_menu = 0;

    // Menu akun user memakai if / else if (tanpa switch-case)
    do {
        tampilkanHeader("KELOLA AKUN USER");
        printf("  Akun : %s\n", username);
        tampilkanGarisBatas();

        printf("\nPILIHAN KELOLA AKUN:\n");
        printf("  [1] Lihat Detail Akun\n");
        printf("  [2] Ubah Password di File\n");
        printf("  [3] Lihat Saldo Akun\n");
        printf("  [4] Top-up Saldo\n");
        printf("  [5] Kembali\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-5): ");
        pilihan_menu = bacaPilihanMenu(5);

        if (pilihan_menu == 1) {
            lihatDetailAkunUser(username);
        } else if (pilihan_menu == 2) {
            ubahPasswordUser(username);
        } else if (pilihan_menu == 3) {
            lihatSaldoUser(username);
        } else if (pilihan_menu == 4) {
            topUpSaldoUser(username);
        } else if (pilihan_menu != 5) {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihan_menu != 5);
}

void menuUser(char username[]) {
    struct Keranjang keranjang[MAKS_KERANJANG];
    int jumlahKeranjang = 0;
    int totalSementara = 0;
    int totalTerakhir = 0;
    int pilihanMenu = 0;

    do {
        tampilkanHeader("MENU PEMBELI (USER)");
        printf("  Akun Aktif : %s | Keranjang : %d item\n", username, jumlahKeranjang);
        tampilkanGarisBatas();

        printf("\nPILIHAN LAYANAN:\n");
        printf("  [1] Kelola Akun (Detail, Password, Saldo, Top-up)\n");
        printf("  [2] Lihat & Cari Produk Katalog\n");
        printf("  [3] Keranjang Belanja\n");
        printf("  [4] Checkout Pembelian\n");
        printf("  [5] Konversi Mata Uang (IDR ke USD)\n");
        printf("  [6] Riwayat Pembelian Saya\n");
        printf("  [7] Logout\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-7): ");
        pilihanMenu = bacaPilihanMenu(7);

        if (pilihanMenu == 1) {
            kelolaAkunUser(username);
        } else if (pilihanMenu == 2) {
            lihatDanCariProduk();
        } else if (pilihanMenu == 3) {
            menuKeranjangBelanja(keranjang, &jumlahKeranjang, &totalSementara);
        } else if (pilihanMenu == 4) {
            checkoutPembelian(username, keranjang, &jumlahKeranjang, &totalSementara, &totalTerakhir);
        } else if (pilihanMenu == 5) {
            konversiMataUang(keranjang, jumlahKeranjang, totalTerakhir);
        } else if (pilihanMenu == 6) {
            riwayatPembelianUser(username);
        } else if (pilihanMenu == 7) {
            printf("\nLogout berhasil. Kembali ke Menu Utama.\n");
            system("pause");
        } else {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihanMenu != 7);
}

// Bagian Anggota 7: Cari Akun User, Kelola Akun User & Laporan Penjualan

// Sequential Search akun user berdasarkan kata kunci username
void cariAkunUserAdmin() {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;

    char kataKunci[30];
    bool ditemukan = false;
    int nomor = 0;
    int i;

    tampilkanHeader("CARI AKUN USER");
    jumlahUser = bacaUser(daftarUser);

    if (jumlahUser == 0) {
        printf("\n[!] Belum ada akun user terdaftar.\n");
        system("pause");
        return;
    }

    printf("Masukkan kata kunci username (tanpa spasi): ");
    if (bacaBarisAman(kataKunci, sizeof(kataKunci)) == false ||
        teksKosong(kataKunci) == true || cekTeksMengandungSpasi(kataKunci) == true) {
        printf("\n[!] Kata kunci tidak valid (maks 29 karakter, tanpa spasi).\n");
        system("pause");
        return;
    }

    printf("\nHasil pencarian \"%s\":\n", kataKunci);
    tampilkanGarisTipis();

    for (i = 0; i < jumlahUser; i++) {
        if (mengandungTeks(daftarUser[i].username, kataKunci) == true) {
            ditemukan = true;
            nomor++;
            printf("  %d. Nama: %s | Username: %s | Saldo: Rp ", nomor, daftarUser[i].nama, daftarUser[i].username);
            cetakRupiah(daftarUser[i].saldo);
            printf("\n");
        }
    }

    if (ditemukan == false) {
        printf("  Tidak ditemukan akun dengan kata kunci \"%s\".\n", kataKunci);
    }
    tampilkanGarisBatas();
    system("pause");
}

void tampilkanSemuaUserAdmin(struct User daftarUser[], int jumlahUser) {
    int i;

    tampilkanHeader("DAFTAR SEMUA AKUN USER");
    if (jumlahUser == 0) {
        printf("\nBelum ada akun user terdaftar.\n");
        system("pause");
        return;
    }

    for (i = 0; i < jumlahUser; i++) {
        printf("  %d. Nama: %s | Username: %s | Saldo: Rp ", i + 1, daftarUser[i].nama, daftarUser[i].username);
        cetakRupiah(daftarUser[i].saldo);
        printf("\n");
    }
    tampilkanGarisBatas();
    system("pause");
}

void hapusAkunUserAdmin(struct User daftarUser[], int *jumlahUser) {
    char username[30];
    int indeks = -1;
    int konfirmasi = 0;
    int i;

    tampilkanHeader("HAPUS AKUN USER");
    if (*jumlahUser == 0) {
        printf("\n[!] Belum ada akun user.\n");
        system("pause");
        return;
    }

    for (i = 0; i < *jumlahUser; i++) {
        printf("  %d. %s (%s) | Saldo: Rp ", i + 1, daftarUser[i].nama, daftarUser[i].username);
        cetakRupiah(daftarUser[i].saldo);
        printf("\n");
    }
    tampilkanGarisTipis();

    printf("Masukkan username yang ingin dihapus: ");
    if (bacaBarisAman(username, sizeof(username)) == false ||
        teksKosong(username) == true || cekTeksMengandungSpasi(username) == true) {
        printf("\n[!] Username tidak valid (maks 29 karakter, tanpa spasi).\n");
        system("pause");
        return;
    }

    indeks = cariIndeksUserByUsername(daftarUser, *jumlahUser, username);
    if (indeks == -1) {
        printf("\n[!] Akun tidak ditemukan.\n");
        system("pause");
        return;
    }

    printf("Yakin menghapus akun %s (%s) dengan saldo Rp ", daftarUser[indeks].nama, daftarUser[indeks].username);
    cetakRupiah(daftarUser[indeks].saldo);
    printf("? (1. Ya / 2. Batal): ");
    scanf("%d", &konfirmasi);
    if (konfirmasi != 1) {
        printf("\nPenghapusan dibatalkan.\n");
        system("pause");
        return;
    }

    for (i = indeks; i < *jumlahUser - 1; i++) {
        daftarUser[i] = daftarUser[i + 1];
    }
    *jumlahUser = *jumlahUser - 1;

    simpanUser(daftarUser, *jumlahUser);
    printf("\nAkun berhasil dihapus dari user.dat.\n");
    system("pause");
}

void kelolaAkunUserAdmin() {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;
    int pilihan = 0;

    do {
        jumlahUser = bacaUser(daftarUser);
        tampilkanHeader("KELOLA AKUN USER");
        printf("  Total Akun Terdaftar : %d akun\n", jumlahUser);
        tampilkanGarisBatas();

        printf("  [1] Lihat Semua Akun User\n");
        printf("  [2] Hapus Akun User\n");
        printf("  [3] Kembali\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-3): ");
        pilihan = bacaPilihanMenu(3);

        if (pilihan == 1) {
            tampilkanSemuaUserAdmin(daftarUser, jumlahUser);
        } else if (pilihan == 2) {
            hapusAkunUserAdmin(daftarUser, &jumlahUser);
        } else if (pilihan != 3) {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihan != 3);
}

void laporanPenjualanAdmin() {
    struct Riwayat riwayat[MAKS_RIWAYAT];
    struct User daftarUser[MAKS_USER];
    int jumlahRiwayat = 0;
    int jumlahUser = 0;

    char namaPembeli[50];
    int indeksUser = -1;
    int totalPendapatan = 0;
    float pendapatanUSD = 0.0;
    int i;

    tampilkanHeader("LAPORAN PENJUALAN & RIWAYAT");
    jumlahRiwayat = bacaRiwayat(riwayat);
    jumlahUser = bacaUser(daftarUser);

    if (jumlahRiwayat == 0) {
        printf("\nBelum ada transaksi tercatat di riwayat.dat.\n");
        system("pause");
        return;
    }

    for (i = 0; i < jumlahRiwayat; i++) {
        indeksUser = cariIndeksUserByUsername(daftarUser, jumlahUser, riwayat[i].username);
        if (indeksUser != -1) {
            strcpy(namaPembeli, daftarUser[indeksUser].nama);
        } else if (strlen(riwayat[i].namaUser) > 0) {
            strcpy(namaPembeli, riwayat[i].namaUser);
        } else {
            strcpy(namaPembeli, riwayat[i].username);
        }

        totalPendapatan = totalPendapatan + riwayat[i].total;
        printf("  %d. Nama User : %s (%s)\n", i + 1, namaPembeli, riwayat[i].username);
        printf("     Tanggal   : %s | Produk: %s (%d pcs) | Total Harga: Rp ",
               riwayat[i].tanggal, riwayat[i].namaProduk, riwayat[i].jumlah);
        cetakRupiah(riwayat[i].total);
        printf("\n");
        tampilkanGarisTipis();
    }

    pendapatanUSD = (float)totalPendapatan / KURS_USD;
    printf("  Total Transaksi Tercatat         : %d item\n", jumlahRiwayat);
    printf("  Total Pendapatan Vending Machine : Rp ");
    cetakRupiah(totalPendapatan);
    printf(" ($ %f)\n", pendapatanUSD);
    tampilkanGarisBatas();
    system("pause");
}

// Bagian Anggota 6: Menu Admin, Kelola Produk, Kelola Stok & Sorting Inventaris

// Selection Sort mengurutkan struct Produk berdasarkan ID menaik (ascending)
void urutkanProdukIDAsc(struct Produk daftarProduk[], int jumlahProduk) {
    int i, j, idxMin;
    struct Produk temp;

    for (i = 0; i < jumlahProduk - 1; i++) {
        idxMin = i;
        for (j = i + 1; j < jumlahProduk; j++) {
            if (daftarProduk[j].id < daftarProduk[idxMin].id) {
                idxMin = j;
            }
        }
        if (idxMin != i) {
            temp = daftarProduk[i];
            daftarProduk[i] = daftarProduk[idxMin];
            daftarProduk[idxMin] = temp;
        }
    }
}

void lihatSemuaProdukAdmin() {
    struct Produk daftarProduk[MAKS_PRODUK];
    int jumlahProduk = 0;

    jumlahProduk = bacaProduk(daftarProduk);
    if (jumlahProduk == 0) {
        tampilkanHeader("DAFTAR PRODUK ADMIN");
        printf("\n[!] Katalog produk masih kosong.\n");
        system("pause");
        return;
    }

    tampilkanDaftarProduk(daftarProduk, jumlahProduk, "Urutan File produk.dat");
    system("pause");
}

void tambahProdukAdmin() {
    struct Produk daftarProduk[MAKS_PRODUK];
    struct Produk produkBaru;
    int jumlahProduk = 0;

    char buangInput[50];
    bool duplikat = false;
    int konfirmasi = 0;
    int i;

    tampilkanHeader("TAMBAH PRODUK BARU");
    jumlahProduk = bacaProduk(daftarProduk);

    if (jumlahProduk >= MAKS_PRODUK) {
        printf("\n[!] Kapasitas produk penuh (maks %d item).\n", MAKS_PRODUK);
        system("pause");
        return;
    }

    printf("ID Produk (angka bulat, contoh 101) : ");
    if (scanf("%d", &produkBaru.id) != 1) {
        fgets(buangInput, sizeof(buangInput), stdin);
        printf("\n[!] ID Produk wajib berupa angka bulat (contoh: 101).\n");
        system("pause");
        return;
    }
    fgets(buangInput, sizeof(buangInput), stdin);

    if (produkBaru.id <= 0) {
        printf("\n[!] ID produk harus lebih besar dari 0.\n");
        system("pause");
        return;
    }

    for (i = 0; i < jumlahProduk; i++) {
        if (daftarProduk[i].id == produkBaru.id) {
            duplikat = true;
        }
    }

    if (duplikat == true) {
        printf("\n[!] ID produk %d sudah terdaftar.\n", produkBaru.id);
        system("pause");
        return;
    }

    printf("Nama Produk (contoh: Coca Cola)     : ");
    if (bacaBarisAman(produkBaru.nama, sizeof(produkBaru.nama)) == false) {
        printf("\n[!] Nama produk terlalu panjang (maks 49 karakter).\n");
        system("pause");
        return;
    }

    printf("Kategori (contoh: Minuman / Snack)  : ");
    if (bacaBarisAman(produkBaru.kategori, sizeof(produkBaru.kategori)) == false) {
        printf("\n[!] Kategori terlalu panjang (maks 29 karakter).\n");
        system("pause");
        return;
    }

    if (teksKosong(produkBaru.nama) == true || teksKosong(produkBaru.kategori) == true) {
        printf("\n[!] Nama dan kategori tidak boleh kosong.\n");
        system("pause");
        return;
    }

    printf("Harga Jual (Rp, angka saja)         : ");
    if (scanf("%d", &produkBaru.harga) != 1) {
        fgets(buangInput, sizeof(buangInput), stdin);
        printf("\n[!] Harga jual wajib berupa angka bulat.\n");
        system("pause");
        return;
    }

    printf("Stok Awal (pcs, angka saja)         : ");
    if (scanf("%d", &produkBaru.stok) != 1) {
        fgets(buangInput, sizeof(buangInput), stdin);
        printf("\n[!] Stok awal wajib berupa angka bulat.\n");
        system("pause");
        return;
    }

    if (produkBaru.harga <= 0 || produkBaru.harga > MAKS_HARGA) {
        printf("\n[!] Harga jual harus antara Rp 1 sampai Rp 500.000.\n");
        system("pause");
        return;
    }

    if (produkBaru.stok < 0 || produkBaru.stok > MAKS_STOK) {
        printf("\n[!] Stok awal harus antara 0 sampai 200 pcs.\n");
        system("pause");
        return;
    }

    printf("\nSimpan [ID %d] %s (%s) - Rp ", produkBaru.id, produkBaru.nama, produkBaru.kategori);
    cetakRupiah(produkBaru.harga);
    printf(" | Stok %d? (1. Ya / 2. Batal): ", produkBaru.stok);
    scanf("%d", &konfirmasi);
    if (konfirmasi != 1) {
        printf("\nPenambahan produk dibatalkan.\n");
        system("pause");
        return;
    }

    daftarProduk[jumlahProduk] = produkBaru;
    jumlahProduk++;

    simpanProduk(daftarProduk, jumlahProduk);
    printf("\nProduk berhasil disimpan ke produk.dat.\n");
    system("pause");
}

void ubahProdukAdmin() {
    struct Produk daftarProduk[MAKS_PRODUK];
    struct Produk produkBaru;
    int jumlahProduk = 0;

    int idCari = 0;
    char buangInput[50];
    int indeks = -1;
    bool duplikat = false;
    int konfirmasi = 0;
    int i;

    tampilkanHeader("UBAH DETAIL PRODUK");
    jumlahProduk = bacaProduk(daftarProduk);

    if (jumlahProduk == 0) {
        printf("\n[!] Katalog produk kosong.\n");
        system("pause");
        return;
    }

    for (i = 0; i < jumlahProduk; i++) {
        printf("  [ID %d] %s (%s) | Rp ", daftarProduk[i].id, daftarProduk[i].nama, daftarProduk[i].kategori);
        cetakRupiah(daftarProduk[i].harga);
        printf(" | Stok: %d\n", daftarProduk[i].stok);
    }
    tampilkanGarisTipis();

    printf("Masukkan ID Produk yang ingin diubah: ");
    scanf("%d", &idCari);

    indeks = cariIndeksProdukByID(daftarProduk, jumlahProduk, idCari);
    if (indeks == -1) {
        printf("\n[!] Produk tidak ditemukan.\n");
        system("pause");
        return;
    }

    printf("\nID Baru (angka bulat, contoh 101)   : ");
    if (scanf("%d", &produkBaru.id) != 1) {
        fgets(buangInput, sizeof(buangInput), stdin);
        printf("\n[!] ID Baru wajib berupa angka bulat.\n");
        system("pause");
        return;
    }
    fgets(buangInput, sizeof(buangInput), stdin);

    if (produkBaru.id <= 0) {
        printf("\n[!] ID Baru harus lebih besar dari 0.\n");
        system("pause");
        return;
    }

    for (i = 0; i < jumlahProduk; i++) {
        if (i != indeks && daftarProduk[i].id == produkBaru.id) {
            duplikat = true;
        }
    }
    if (duplikat == true) {
        printf("\n[!] ID baru sudah digunakan produk lain.\n");
        system("pause");
        return;
    }

    printf("Nama Baru (contoh: Coca Cola)       : ");
    if (bacaBarisAman(produkBaru.nama, sizeof(produkBaru.nama)) == false) {
        printf("\n[!] Nama baru terlalu panjang (maks 49 karakter).\n");
        system("pause");
        return;
    }

    printf("Kategori Baru (contoh: Minuman)     : ");
    if (bacaBarisAman(produkBaru.kategori, sizeof(produkBaru.kategori)) == false) {
        printf("\n[!] Kategori baru terlalu panjang (maks 29 karakter).\n");
        system("pause");
        return;
    }

    if (teksKosong(produkBaru.nama) == true || teksKosong(produkBaru.kategori) == true) {
        printf("\n[!] Nama dan kategori tidak boleh kosong.\n");
        system("pause");
        return;
    }

    printf("Harga Baru (Rp, angka saja)         : ");
    if (scanf("%d", &produkBaru.harga) != 1) {
        fgets(buangInput, sizeof(buangInput), stdin);
        printf("\n[!] Harga baru wajib berupa angka bulat.\n");
        system("pause");
        return;
    }

    printf("Stok Baru (pcs, angka saja)         : ");
    if (scanf("%d", &produkBaru.stok) != 1) {
        fgets(buangInput, sizeof(buangInput), stdin);
        printf("\n[!] Stok baru wajib berupa angka bulat.\n");
        system("pause");
        return;
    }

    if (produkBaru.harga <= 0 || produkBaru.harga > MAKS_HARGA) {
        printf("\n[!] Harga baru harus antara Rp 1 sampai Rp 500.000.\n");
        system("pause");
        return;
    }

    if (produkBaru.stok < 0 || produkBaru.stok > MAKS_STOK) {
        printf("\n[!] Stok baru harus antara 0 sampai 200 pcs.\n");
        system("pause");
        return;
    }

    printf("Simpan perubahan data produk? (1. Ya / 2. Batal): ");
    scanf("%d", &konfirmasi);
    if (konfirmasi != 1) {
        printf("\nPerubahan dibatalkan.\n");
        system("pause");
        return;
    }

    daftarProduk[indeks] = produkBaru;

    simpanProduk(daftarProduk, jumlahProduk);
    printf("\nData produk berhasil diperbarui.\n");
    system("pause");
}

void hapusProdukAdmin() {
    struct Produk daftarProduk[MAKS_PRODUK];
    int jumlahProduk = 0;

    int idHapus = 0;
    int indeks = -1;
    int konfirmasi = 0;
    int i;

    tampilkanHeader("HAPUS PRODUK");
    jumlahProduk = bacaProduk(daftarProduk);

    if (jumlahProduk == 0) {
        printf("\n[!] Katalog produk kosong.\n");
        system("pause");
        return;
    }

    for (i = 0; i < jumlahProduk; i++) {
        printf("  [ID %d] %s | Stok: %d\n", daftarProduk[i].id, daftarProduk[i].nama, daftarProduk[i].stok);
    }
    tampilkanGarisTipis();

    printf("Masukkan ID Produk yang ingin dihapus: ");
    scanf("%d", &idHapus);

    indeks = cariIndeksProdukByID(daftarProduk, jumlahProduk, idHapus);
    if (indeks == -1) {
        printf("\n[!] Produk tidak ditemukan.\n");
        system("pause");
        return;
    }

    printf("Yakin menghapus \"%s\"? (1. Ya / 2. Batal): ", daftarProduk[indeks].nama);
    scanf("%d", &konfirmasi);
    if (konfirmasi != 1) {
        printf("\nPenghapusan dibatalkan.\n");
        system("pause");
        return;
    }

    for (i = indeks; i < jumlahProduk - 1; i++) {
        daftarProduk[i] = daftarProduk[i + 1];
    }
    jumlahProduk--;

    simpanProduk(daftarProduk, jumlahProduk);
    printf("\nProduk berhasil dihapus dari produk.dat.\n");
    system("pause");
}

void kelolaProdukAdmin() {
    int pilihan = 0;

    do {
        tampilkanHeader("KELOLA DATA PRODUK");
        printf("  [1] Lihat Seluruh Produk\n");
        printf("  [2] Tambah Produk Baru\n");
        printf("  [3] Ubah Detail Produk\n");
        printf("  [4] Hapus Produk\n");
        printf("  [5] Kembali\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-5): ");
        pilihan = bacaPilihanMenu(5);

        if (pilihan == 1) {
            lihatSemuaProdukAdmin();
        } else if (pilihan == 2) {
            tambahProdukAdmin();
        } else if (pilihan == 3) {
            ubahProdukAdmin();
        } else if (pilihan == 4) {
            hapusProdukAdmin();
        } else if (pilihan != 5) {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihan != 5);
}

void kelolaStokAdmin() {
    struct Produk daftarProduk[MAKS_PRODUK];
    int jumlahProduk = 0;

    int pilihan = 0;
    int idCari = 0;
    int jumlahUbah = 0;
    int indeks = -1;
    int i;

    do {
        jumlahProduk = bacaProduk(daftarProduk);
        tampilkanHeader("KELOLA STOK PRODUK");

        if (jumlahProduk == 0) {
            printf("\n[!] Katalog produk masih kosong.\n");
            system("pause");
            return;
        }

        for (i = 0; i < jumlahProduk; i++) {
            printf("  [ID %d] %s | Sisa Stok: %d pcs\n", daftarProduk[i].id, daftarProduk[i].nama, daftarProduk[i].stok);
        }
        tampilkanGarisTipis();

        printf("  [1] Tambah Stok Produk\n");
        printf("  [2] Kurangi Stok Produk\n");
        printf("  [3] Kembali\n");
        printf("Pilih menu (1-3): ");
        pilihan = bacaPilihanMenu(3);

        if (pilihan == 1 || pilihan == 2) {
            printf("Masukkan ID Produk: ");
            scanf("%d", &idCari);
            indeks = cariIndeksProdukByID(daftarProduk, jumlahProduk, idCari);
            if (indeks == -1) {
                printf("\n[!] Produk tidak ditemukan.\n");
                system("pause");
            } else {
                printf("Masukkan jumlah unit: ");
                scanf("%d", &jumlahUbah);
                if (jumlahUbah <= 0) {
                    printf("\n[!] Jumlah harus lebih dari 0.\n");
                } else if (pilihan == 1 && (jumlahUbah > MAKS_STOK || daftarProduk[indeks].stok > MAKS_STOK - jumlahUbah)) {
                    printf("\n[!] Penambahan melebihi batas maksimum stok (200 pcs).\n");
                } else if (pilihan == 1) {
                    daftarProduk[indeks].stok = daftarProduk[indeks].stok + jumlahUbah;
                    simpanProduk(daftarProduk, jumlahProduk);
                    printf("\nStok %s berhasil ditambah. Sisa stok terbaru: %d pcs.\n", daftarProduk[indeks].nama, daftarProduk[indeks].stok);
                } else if (jumlahUbah > daftarProduk[indeks].stok) {
                    printf("\n[!] Pengurangan melebihi sisa stok (%d pcs).\n", daftarProduk[indeks].stok);
                } else {
                    daftarProduk[indeks].stok = daftarProduk[indeks].stok - jumlahUbah;
                    simpanProduk(daftarProduk, jumlahProduk);
                    printf("\nStok %s berhasil dikurangi. Sisa stok terbaru: %d pcs.\n", daftarProduk[indeks].nama, daftarProduk[indeks].stok);
                }
                system("pause");
            }
        } else if (pilihan != 3) {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihan != 3);
}

void pengelolaanDataProdukAdmin() {
    struct Produk daftarProduk[MAKS_PRODUK];
    int jumlahProduk = 0;
    int pilihan = 0;

    do {
        jumlahProduk = bacaProduk(daftarProduk);
        tampilkanHeader("PENGELOLAAN DATA PRODUK (SORTING)");

        if (jumlahProduk == 0) {
            printf("\n[!] Katalog produk kosong.\n");
            system("pause");
            return;
        }

        printf("  [1] Urutkan Berdasarkan ID (Selection Sort)\n");
        printf("  [2] Urutkan Berdasarkan Nama A-Z (Bubble Sort)\n");
        printf("  [3] Urutkan Berdasarkan Harga Termurah (Bubble Sort)\n");
        printf("  [4] Urutkan Berdasarkan Stok Terbanyak (Bubble Sort)\n");
        printf("  [5] Kembali\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-5): ");
        pilihan = bacaPilihanMenu(5);

        if (pilihan == 1) {
            urutkanProdukIDAsc(daftarProduk, jumlahProduk);
            tampilkanDaftarProduk(daftarProduk, jumlahProduk, "ID Ascending (Selection Sort)");
            system("pause");
        } else if (pilihan == 2) {
            urutkanProdukNamaAsc(daftarProduk, jumlahProduk);
            tampilkanDaftarProduk(daftarProduk, jumlahProduk, "Nama A-Z (Bubble Sort)");
            system("pause");
        } else if (pilihan == 3) {
            urutkanProdukHargaAsc(daftarProduk, jumlahProduk);
            tampilkanDaftarProduk(daftarProduk, jumlahProduk, "Harga Termurah (Bubble Sort)");
            system("pause");
        } else if (pilihan == 4) {
            urutkanProdukStokDesc(daftarProduk, jumlahProduk);
            tampilkanDaftarProduk(daftarProduk, jumlahProduk, "Stok Terbanyak (Bubble Sort)");
            system("pause");
        } else if (pilihan != 5) {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihan != 5);
}

void menuAdmin() {
    int pilihan = 0;

    do {
        tampilkanHeader("PANEL ADMIN (PENGELOLA)");
        printf("  [1] Kelola Produk (Lihat, Tambah, Ubah, Hapus)\n");
        printf("  [2] Kelola Stok Produk (Tambah / Kurangi Stok)\n");
        printf("  [3] Pengelolaan Data Produk (Sorting)\n");
        printf("  [4] Cari Akun User\n");
        printf("  [5] Kelola Akun User (Lihat & Hapus Akun)\n");
        printf("  [6] Laporan Penjualan & Riwayat\n");
        printf("  [7] Logout Admin\n");
        tampilkanGarisTipis();
        printf("Pilih menu (1-7): ");
        pilihan = bacaPilihanMenu(7);

        if (pilihan == 1) {
            kelolaProdukAdmin();
        } else if (pilihan == 2) {
            kelolaStokAdmin();
        } else if (pilihan == 3) {
            pengelolaanDataProdukAdmin();
        } else if (pilihan == 4) {
            cariAkunUserAdmin();
        } else if (pilihan == 5) {
            kelolaAkunUserAdmin();
        } else if (pilihan == 6) {
            laporanPenjualanAdmin();
        } else if (pilihan == 7) {
            printf("\nLogout admin berhasil.\n");
            system("pause");
        } else {
            printf("\n[!] Pilihan tidak valid.\n");
            system("pause");
        }
    } while (pilihan != 7);
}

// Bagian Anggota 2: Registrasi User, Login User & Login Admin

// Binary Search untuk mengecek apakah username sudah terdaftar (sesuai flowchart Cek Username)
bool cekUsernameSudahAda(struct User daftarUser[], int jumlahUser, char username[]) {
    struct User salinan[MAKS_USER];
    struct User temp;
    int i, j;
    int batasAwal = 0;
    int batasAkhir = jumlahUser - 1;
    int titikTengah = 0;
    int hasilBanding = 0;
    bool ditemukan = false;

    for (i = 0; i < jumlahUser; i++) {
        salinan[i] = daftarUser[i];
    }

    for (i = 0; i < jumlahUser - 1; i++) {
        for (j = 0; j < jumlahUser - 1 - i; j++) {
            if (strcmp(salinan[j].username, salinan[j + 1].username) > 0) {
                temp = salinan[j];
                salinan[j] = salinan[j + 1];
                salinan[j + 1] = temp;
            }
        }
    }

    while (batasAwal <= batasAkhir && ditemukan == false) {
        titikTengah = (batasAwal + batasAkhir) / 2;
        hasilBanding = strcmp(salinan[titikTengah].username, username);
        if (hasilBanding == 0) {
            ditemukan = true;
        } else if (hasilBanding < 0) {
            batasAwal = titikTengah + 1;
        } else {
            batasAkhir = titikTengah - 1;
        }
    }

    return ditemukan;
}

void registrasiUser() {
    struct User daftarUser[MAKS_USER];
    struct User userBaru;
    int jumlahUser = 0;
    bool ditemukan = false;
    int konfirmasi = 0;

    tampilkanHeader("REGISTRASI USER BARU");
    jumlahUser = bacaUser(daftarUser);

    if (jumlahUser >= MAKS_USER) {
        printf("\n[!] Kapasitas akun user sudah penuh.\n");
        system("pause");
        return;
    }

    printf("Nama Lengkap (boleh spasi) : ");
    if (bacaBarisAman(userBaru.nama, sizeof(userBaru.nama)) == false) {
        printf("\n[!] Nama terlalu panjang (maks 49 karakter).\n");
        system("pause");
        return;
    }

    printf("Username (tanpa spasi)     : ");
    if (bacaBarisAman(userBaru.username, sizeof(userBaru.username)) == false) {
        printf("\n[!] Username terlalu panjang (maks 29 karakter).\n");
        system("pause");
        return;
    }

    printf("Password (tanpa spasi)     : ");
    if (bacaBarisAman(userBaru.password, sizeof(userBaru.password)) == false) {
        printf("\n[!] Password terlalu panjang (maks 29 karakter).\n");
        system("pause");
        return;
    }

    if (teksKosong(userBaru.nama) == true || teksKosong(userBaru.username) == true || teksKosong(userBaru.password) == true) {
        printf("\n[!] Nama, username, dan password tidak boleh kosong.\n");
        system("pause");
        return;
    }

    if (cekTeksMengandungSpasi(userBaru.username) == true || cekTeksMengandungSpasi(userBaru.password) == true) {
        printf("\n[!] Username dan password tidak boleh mengandung spasi atau tab.\n");
        system("pause");
        return;
    }

    if (strcmp(userBaru.username, ADMIN_USER) == 0) {
        printf("\n[!] Username tersebut tidak dapat digunakan.\n");
        system("pause");
        return;
    }

    ditemukan = cekUsernameSudahAda(daftarUser, jumlahUser, userBaru.username);
    if (ditemukan == true) {
        printf("\n[!] Username tidak tersedia. Gunakan username lain.\n");
        system("pause");
        return;
    }

    printf("\nSimpan akun \"%s\" (username: %s)?\n", userBaru.nama, userBaru.username);
    printf("  [1] Ya, Simpan\n");
    printf("  [2] Batal\n");
    printf("Pilih (1/2): ");
    scanf("%d", &konfirmasi);

    if (konfirmasi != 1) {
        printf("\nPendaftaran dibatalkan.\n");
        system("pause");
        return;
    }

    userBaru.saldo = 0;
    daftarUser[jumlahUser] = userBaru;
    jumlahUser++;

    simpanUser(daftarUser, jumlahUser);
    printf("\nRegistrasi berhasil! Saldo awal Rp 0. Silakan login.\n");
    system("pause");
}

void loginUser() {
    struct User daftarUser[MAKS_USER];
    int jumlahUser = 0;

    char username[30];
    char password[30];
    int kesempatan = 3;
    int indeksCocok = -1;
    bool berhasil = false;
    bool okUser = false;
    bool okPass = false;
    int i;

    tampilkanHeader("LOGIN USER (PEMBELI)");
    jumlahUser = bacaUser(daftarUser);

    if (jumlahUser == 0) {
        printf("\n[!] Belum ada akun terdaftar. Silakan registrasi dulu.\n");
        system("pause");
        return;
    }

    while (kesempatan > 0 && berhasil == false) {
        printf("\nSisa kesempatan : %d\n", kesempatan);
        printf("Username : ");
        okUser = bacaBarisAman(username, sizeof(username));

        printf("Password : ");
        okPass = bacaBarisAman(password, sizeof(password));

        if (okUser == true && okPass == true && strlen(username) > 0 && strlen(password) > 0) {
            for (i = 0; i < jumlahUser; i++) {
                if (strcmp(daftarUser[i].username, username) == 0 && strcmp(daftarUser[i].password, password) == 0) {
                    berhasil = true;
                    indeksCocok = i;
                }
            }
        }

        if (berhasil == false) {
            kesempatan = kesempatan - 1;
            printf("\n[!] Username atau password salah.\n");
            printf("[!] Sisa kesempatan login Anda : %d kali\n", kesempatan);
        }
    }

    if (berhasil == true) {
        printf("\nLogin berhasil! Selamat datang, %s.\n", daftarUser[indeksCocok].nama);
        system("pause");
        menuUser(username);
    } else {
        printf("\n[!] Login Gagal. Kesempatan habis, kembali ke Menu Utama.\n");
        system("pause");
    }
}

void loginAdmin() {
    char namaAdmin[30];
    char password[30];
    int kesempatan = 3;
    bool berhasil = false;
    bool okUser = false;
    bool okPass = false;

    tampilkanHeader("LOGIN ADMIN (PENGELOLA)");

    while (kesempatan > 0 && berhasil == false) {
        printf("\nSisa kesempatan : %d\n", kesempatan);
        printf("Username Admin : ");
        okUser = bacaBarisAman(namaAdmin, sizeof(namaAdmin));

        printf("Password Admin : ");
        okPass = bacaBarisAman(password, sizeof(password));

        if (okUser == true && okPass == true &&
            strlen(namaAdmin) > 0 && strlen(password) > 0 &&
            strcmp(namaAdmin, ADMIN_USER) == 0 && strcmp(password, ADMIN_PASS) == 0) {
            berhasil = true;
        } else {
            kesempatan = kesempatan - 1;
            printf("\n[!] Username atau password admin salah.\n");
            printf("[!] Sisa kesempatan login Anda : %d kali\n", kesempatan);
        }
    }

    if (berhasil == true) {
        printf("\nLogin admin berhasil!\n");
        system("pause");
        menuAdmin();
    } else {
        printf("\n[!] Kesempatan Habis. Kembali ke Menu Utama.\n");
        system("pause");
    }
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
