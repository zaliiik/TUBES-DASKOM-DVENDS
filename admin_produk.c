// Bagian Anggota 6: Kelola Produk (Tambah, Ubah, Hapus remove/rename, Sorting, Stok) & Menu Admin

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Produk {
    int id;
    char nama[50];
    char kategori[30];
    int harga;
    int stok;
};

void tampilkanJudul(const char judul[]);
void cetakRupiah(long long angka);
void bacaTeks(char teks[], int ukuran);
int bacaAngka(int *hasil);
int bacaPilihan(int keluar);
int bandingkanTanpaCase(const char a[], const char b[]);
int cariProdukByIDFile(int idCari, struct Produk *hasil);
struct Produk *muatSemuaProduk(int *jumlah);
void urutkanProdukNamaAsc(struct Produk *data, int n);
void urutkanProdukHargaAsc(struct Produk *data, int n);
void urutkanProdukStokDesc(struct Produk *data, int n);
void tampilkanDaftarProduk(const struct Produk *data, int n, const char ket[]);
int cariProdukBinaryNama(const struct Produk *data, int n, const char namaCari[]);
void kelolaAkunUserAdmin();
void laporanPenjualanAdmin();

void urutkanProdukIDAsc(struct Produk *data, int n);
void tambahProdukAdmin();
void ubahProdukAdmin();
void hapusProdukAdmin();
void daftarProdukAdmin();
void kelolaStokAdmin();
void kelolaProdukAdmin();
void menuAdmin();

// Selection Sort mengurutkan produk berdasarkan ID menaik (ascending)
void urutkanProdukIDAsc(struct Produk *data, int n) {
    int i, j, idxMin;
    struct Produk temp;

    for (i = 0; i < n - 1; i++) {
        idxMin = i;
        for (j = i + 1; j < n; j++) {
            if (data[j].id < data[idxMin].id) {
                idxMin = j;
            }
        }
        if (idxMin != i) {
            temp = data[i];
            data[i] = data[idxMin];
            data[idxMin] = temp;
        }
    }
}

// Menambah produk baru ke produk.dat memakai mode "ab" (Tambah_produk.png)
void tambahProdukAdmin() {
    FILE *fp = NULL;
    struct Produk baru;
    struct Produk cek;

    tampilkanJudul("TAMBAH PRODUK");
    printf("ID Produk (angka > 0) : ");
    if (bacaAngka(&baru.id) == 0 || baru.id <= 0) {
        printf("[!] ID produk tidak valid.\n");
        return;
    }
    if (cariProdukByIDFile(baru.id, &cek) != -1) {
        printf("[!] ID produk sudah terdaftar.\n");
        return;
    }

    printf("Nama Produk           : ");
    bacaTeks(baru.nama, (int)sizeof(baru.nama));
    printf("Kategori              : ");
    bacaTeks(baru.kategori, (int)sizeof(baru.kategori));
    if (baru.nama[0] == '\0' || baru.kategori[0] == '\0') {
        printf("[!] Nama dan kategori tidak boleh kosong.\n");
        return;
    }

    fp = fopen("produk.dat", "rb");
    if (fp != NULL) {
        while (fread(&cek, sizeof(struct Produk), 1, fp) == 1) {
            if (bandingkanTanpaCase(cek.nama, baru.nama) == 0) {
                fclose(fp);
                printf("[!] Nama produk sudah terdaftar.\n");
                return;
            }
        }
        fclose(fp);
    }

    printf("Harga (Rp)            : ");
    if (bacaAngka(&baru.harga) == 0 || baru.harga <= 0 || baru.harga > 500000) {
        printf("[!] Harga harus antara Rp 1 - Rp 500.000.\n");
        return;
    }
    printf("Stok Awal             : ");
    if (bacaAngka(&baru.stok) == 0 || baru.stok < 0 || baru.stok > 200) {
        printf("[!] Stok harus antara 0 - 200.\n");
        return;
    }

    fp = fopen("produk.dat", "ab");
    if (fp != NULL) {
        fwrite(&baru, sizeof(struct Produk), 1, fp);
        fclose(fp);
        printf("Produk \"%s\" berhasil ditambahkan.\n", baru.nama);
    }
}

// Mengubah detail produk dengan Binary Search nama + update "rb+" & fseek (Ubah_detail_produk.png)
void ubahProdukAdmin() {
    FILE *fp = NULL;
    int n = 0;
    struct Produk *data = muatSemuaProduk(&n);
    struct Produk p;
    char namaCari[50];
    int idTarget = -1;
    int idx = -1;

    tampilkanJudul("UBAH DETAIL PRODUK");
    if (data == NULL) {
        printf("[!] Katalog produk kosong.\n");
        return;
    }

    urutkanProdukNamaAsc(data, n);
    tampilkanDaftarProduk(data, n, "DAFTAR PRODUK");
    printf("Masukkan nama produk yang ingin diubah: ");
    bacaTeks(namaCari, (int)sizeof(namaCari));

    idx = cariProdukBinaryNama(data, n, namaCari);
    if (idx != -1) {
        idTarget = data[idx].id;
    }
    free(data);

    if (idTarget == -1) {
        printf("[!] Produk tidak ditemukan.\n");
        return;
    }

    idx = cariProdukByIDFile(idTarget, &p);
    if (idx == -1) {
        printf("[!] Produk tidak ditemukan.\n");
        return;
    }

    printf("Nama Baru (sebelum: %s)     : ", p.nama);
    bacaTeks(p.nama, (int)sizeof(p.nama));
    printf("Kategori Baru (sebelum: %s) : ", p.kategori);
    bacaTeks(p.kategori, (int)sizeof(p.kategori));
    printf("Harga Baru (Rp)             : ");
    if (bacaAngka(&p.harga) == 0 || p.harga <= 0 || p.harga > 500000) {
        printf("[!] Harga tidak valid.\n");
        return;
    }
    printf("Stok Baru                   : ");
    if (bacaAngka(&p.stok) == 0 || p.stok < 0 || p.stok > 200) {
        printf("[!] Stok tidak valid.\n");
        return;
    }
    if (p.nama[0] == '\0' || p.kategori[0] == '\0') {
        printf("[!] Nama dan kategori tidak boleh kosong.\n");
        return;
    }

    fp = fopen("produk.dat", "rb+");
    if (fp != NULL) {
        fseek(fp, (long)idx * (long)sizeof(struct Produk), SEEK_SET);
        fwrite(&p, sizeof(struct Produk), 1, fp);
        fflush(fp);
        fclose(fp);
        printf("Detail produk berhasil diperbarui.\n");
    }
}

// Menghapus produk memakai produk_2.dat + remove() + rename() (Hapus_produk.png & Modul Hal. 15)
void hapusProdukAdmin() {
    FILE *fpLama = fopen("produk.dat", "rb");
    FILE *fpBaru = NULL;
    struct Produk p;
    char namaHapus[50];
    int ditemukan = 0;
    int adaSisa = 0;

    tampilkanJudul("HAPUS PRODUK");
    if (fpLama == NULL) {
        printf("[!] Katalog produk kosong.\n");
        return;
    }

    while (fread(&p, sizeof(struct Produk), 1, fpLama) == 1) {
        printf("  [ID %d] %s | Stok: %d\n", p.id, p.nama, p.stok);
    }
    rewind(fpLama);

    printf("Masukkan nama produk yang ingin dihapus: ");
    bacaTeks(namaHapus, (int)sizeof(namaHapus));
    fpBaru = fopen("produk_2.dat", "wb");
    if (fpBaru == NULL) {
        fclose(fpLama);
        return;
    }

    while (fread(&p, sizeof(struct Produk), 1, fpLama) == 1) {
        if (bandingkanTanpaCase(p.nama, namaHapus) == 0) {
            ditemukan = 1;
        } else {
            fwrite(&p, sizeof(struct Produk), 1, fpBaru);
            adaSisa = 1;
        }
    }
    fclose(fpLama);
    fclose(fpBaru);

    if (ditemukan == 0) {
        remove("produk_2.dat");
        printf("[!] Produk tidak ditemukan.\n");
        return;
    }

    remove("produk.dat");
    if (adaSisa == 1) {
        rename("produk_2.dat", "produk.dat");
    } else {
        remove("produk_2.dat");
    }
    printf("Produk berhasil dihapus dari produk.dat.\n");
}

// Menampilkan daftar produk terurut ID (Selection Sort) & pilihan sorting lain (Daftar_Produk.png)
void daftarProdukAdmin() {
    int n = 0;
    struct Produk *data = muatSemuaProduk(&n);
    int pilihan = 0;

    if (data == NULL) {
        tampilkanJudul("DAFTAR PRODUK");
        printf("[!] Katalog produk kosong.\n");
        return;
    }

    urutkanProdukIDAsc(data, n);
    tampilkanDaftarProduk(data, n, "DAFTAR PRODUK (URUT ID)");

    do {
        printf("\n  [1] Urut ID (Selection Sort)\n");
        printf("  [2] Urut Nama A-Z (Bubble Sort)\n");
        printf("  [3] Urut Harga Termurah (Insertion Sort)\n");
        printf("  [4] Urut Stok Terbanyak (Selection Sort)\n");
        printf("  [5] Kembali\n");
        printf("Pilih menu (1-5): ");
        pilihan = bacaPilihan(5);

        switch (pilihan) {
            case 1: urutkanProdukIDAsc(data, n); tampilkanDaftarProduk(data, n, "URUT ID"); break;
            case 2: urutkanProdukNamaAsc(data, n); tampilkanDaftarProduk(data, n, "URUT NAMA A-Z"); break;
            case 3: urutkanProdukHargaAsc(data, n); tampilkanDaftarProduk(data, n, "URUT HARGA"); break;
            case 4: urutkanProdukStokDesc(data, n); tampilkanDaftarProduk(data, n, "URUT STOK"); break;
            case 5: break;
            default: printf("[!] Pilihan tidak valid.\n"); break;
        }
    } while (pilihan != 5);

    free(data);
}

// Menambah atau mengurangi stok produk langsung di produk.dat ("rb+" + fseek)
void kelolaStokAdmin() {
    FILE *fp = NULL;
    struct Produk p;
    int pilihan = 0;
    int idCari = 0;
    int jumlah = 0;
    int idx = -1;

    do {
        tampilkanJudul("KELOLA STOK PRODUK");
        fp = fopen("produk.dat", "rb");
        if (fp == NULL) {
            printf("[!] Katalog produk kosong.\n");
            return;
        }
        while (fread(&p, sizeof(struct Produk), 1, fp) == 1) {
            printf("  [ID %d] %s | Sisa Stok: %d\n", p.id, p.nama, p.stok);
        }
        fclose(fp);

        printf("  [1] Tambah Stok\n  [2] Kurangi Stok\n  [3] Kembali\nPilih menu (1-3): ");
        pilihan = bacaPilihan(3);
        if (pilihan == 1 || pilihan == 2) {
            printf("Masukkan ID Produk: ");
            if (bacaAngka(&idCari) == 0) {
                printf("[!] ID harus berupa angka.\n");
                continue;
            }
            idx = cariProdukByIDFile(idCari, &p);
            if (idx == -1) {
                printf("[!] Produk tidak ditemukan.\n");
                continue;
            }
            printf("Masukkan jumlah unit: ");
            if (bacaAngka(&jumlah) == 0 || jumlah <= 0) {
                printf("[!] Jumlah tidak valid.\n");
                continue;
            }
            if (pilihan == 1 && p.stok + jumlah > 200) {
                printf("[!] Melebihi batas stok maksimum (200).\n");
                continue;
            }
            if (pilihan == 2 && jumlah > p.stok) {
                printf("[!] Pengurangan melebihi sisa stok.\n");
                continue;
            }
            if (pilihan == 1) {
                p.stok = p.stok + jumlah;
            } else {
                p.stok = p.stok - jumlah;
            }
            fp = fopen("produk.dat", "rb+");
            if (fp != NULL) {
                fseek(fp, (long)idx * (long)sizeof(struct Produk), SEEK_SET);
                fwrite(&p, sizeof(struct Produk), 1, fp);
                fflush(fp);
                fclose(fp);
                printf("Stok %s berhasil diperbarui. Sisa stok: %d\n", p.nama, p.stok);
            }
        } else if (pilihan != 3) {
            printf("[!] Pilihan tidak valid.\n");
        }
    } while (pilihan != 3);
}

void kelolaProdukAdmin() {
    int pilihan = 0;

    do {
        tampilkanJudul("KELOLA PRODUK");
        printf("  [1] Tambah Produk\n");
        printf("  [2] Ubah Detail Produk\n");
        printf("  [3] Hapus Produk\n");
        printf("  [4] Daftar Produk (Sorting)\n");
        printf("  [5] Kelola Stok Produk\n");
        printf("  [6] Kembali\n");
        printf("Pilih menu (1-6): ");
        pilihan = bacaPilihan(6);

        switch (pilihan) {
            case 1: tambahProdukAdmin(); break;
            case 2: ubahProdukAdmin(); break;
            case 3: hapusProdukAdmin(); break;
            case 4: daftarProdukAdmin(); break;
            case 5: kelolaStokAdmin(); break;
            case 6: break;
            default: printf("[!] Pilihan tidak valid.\n"); break;
        }
    } while (pilihan != 6);
}

void menuAdmin() {
    int pilihan = 0;

    do {
        tampilkanJudul("MENU ADMIN");
        printf("  [1] Kelola Akun User\n");
        printf("  [2] Kelola Produk\n");
        printf("  [3] Riwayat & Laporan Penjualan\n");
        printf("  [4] Logout\n");
        printf("Pilih menu (1-4): ");
        pilihan = bacaPilihan(4);

        switch (pilihan) {
            case 1: kelolaAkunUserAdmin(); break;
            case 2: kelolaProdukAdmin(); break;
            case 3: laporanPenjualanAdmin(); break;
            case 4: printf("\nLogout admin berhasil.\n"); break;
            default: printf("[!] Pilihan tidak valid.\n"); break;
        }
    } while (pilihan != 4);
}
