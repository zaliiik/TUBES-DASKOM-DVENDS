// Bagian Anggota 4: Katalog Produk (Sorting & Binary Search) & Keranjang Belanja (keranjang.dat)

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

struct Keranjang {
    int idProduk;
    char nama[50];
    int harga;
    int jumlah;
};

void tampilkanJudul(const char judul[]);
void cetakRupiah(long long angka);
void bacaTeks(char teks[], int ukuran);
int bacaAngka(int *hasil);
int bacaPilihan(int keluar);
int bandingkanTanpaCase(const char a[], const char b[]);
int mengandungKata(const char teks[], const char kunci[]);
int hitungRecord(const char namaFile[], size_t ukuran);
int cariProdukByIDFile(int idCari, struct Produk *hasil);
struct Produk *muatSemuaProduk(int *jumlah);

void urutkanProdukNamaAsc(struct Produk *data, int n);
void urutkanProdukHargaAsc(struct Produk *data, int n);
void urutkanProdukStokDesc(struct Produk *data, int n);
void tampilkanDaftarProduk(const struct Produk *data, int n, const char ket[]);
int cariProdukBinaryNama(const struct Produk *data, int n, const char namaCari[]);
void cariProdukUser();
void lihatDanCariProduk();
long long tampilkanKeranjang();
void tambahItemKeranjang();
void ubahJumlahKeranjang();
void hapusItemKeranjang();
void menuKeranjangBelanja();

// Bubble Sort mengurutkan produk berdasarkan nama A-Z
void urutkanProdukNamaAsc(struct Produk *data, int n) {
    int i, j;
    struct Produk temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (bandingkanTanpaCase(data[j].nama, data[j + 1].nama) > 0) {
                temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
}

// Insertion Sort mengurutkan produk berdasarkan harga termurah
void urutkanProdukHargaAsc(struct Produk *data, int n) {
    int i, j;
    struct Produk sisip;

    for (i = 1; i < n; i++) {
        sisip = data[i];
        j = i;
        while (j > 0 && sisip.harga < data[j - 1].harga) {
            data[j] = data[j - 1];
            j--;
        }
        data[j] = sisip;
    }
}

// Selection Sort mengurutkan produk berdasarkan stok terbanyak
void urutkanProdukStokDesc(struct Produk *data, int n) {
    int i, j, idxMaks;
    struct Produk temp;

    for (i = 0; i < n - 1; i++) {
        idxMaks = i;
        for (j = i + 1; j < n; j++) {
            if (data[j].stok > data[idxMaks].stok) {
                idxMaks = j;
            }
        }
        if (idxMaks != i) {
            temp = data[i];
            data[i] = data[idxMaks];
            data[idxMaks] = temp;
        }
    }
}

void tampilkanDaftarProduk(const struct Produk *data, int n, const char ket[]) {
    int i;
    const struct Produk *ptr = NULL;

    tampilkanJudul(ket);
    if (n == 0 || data == NULL) {
        printf("  [!] Katalog produk masih kosong.\n");
        return;
    }
    for (i = 0; i < n; i++) {
        ptr = &data[i];
        printf("  %d. [ID %d] %s | %s | Rp ", i + 1, ptr->id, ptr->nama, ptr->kategori);
        cetakRupiah((long long)ptr->harga);
        printf(" | Stok: %d\n", ptr->stok);
    }
}

// Binary Search mencari nama produk pada data terurut A-Z (Melihat_dan_mencari_item.png)
int cariProdukBinaryNama(const struct Produk *data, int n, const char namaCari[]) {
    int batasAwal = 0;
    int batasAkhir = n - 1;
    int nilaiTengah = 0;
    int banding = 0;

    while (batasAwal <= batasAkhir) {
        nilaiTengah = (batasAwal + batasAkhir) / 2;
        banding = bandingkanTanpaCase(data[nilaiTengah].nama, namaCari);
        if (banding == 0) {
            return nilaiTengah;
        } else if (banding < 0) {
            batasAwal = nilaiTengah + 1;
        } else {
            batasAkhir = nilaiTengah - 1;
        }
    }
    return -1;
}

void cariProdukUser() {
    int n = 0;
    struct Produk *data = muatSemuaProduk(&n);
    char kunci[50];
    int idx = -1;
    int ketemu = 0;
    int i;

    tampilkanJudul("CARI PRODUK");
    if (data == NULL) {
        printf("  [!] Katalog produk masih kosong.\n");
        return;
    }

    printf("Masukkan nama produk: ");
    bacaTeks(kunci, (int)sizeof(kunci));
    if (kunci[0] == '\0') {
        free(data);
        printf("[!] Kata kunci kosong.\n");
        return;
    }

    urutkanProdukNamaAsc(data, n);
    idx = cariProdukBinaryNama(data, n, kunci);
    printf("\nHasil pencarian \"%s\":\n", kunci);

    if (idx != -1) {
        ketemu = 1;
        printf("  [Posisi %d] [ID %d] %s | %s | Rp ", idx + 1, data[idx].id, data[idx].nama, data[idx].kategori);
        cetakRupiah((long long)data[idx].harga);
        printf(" | Stok: %d\n", data[idx].stok);
    } else {
        for (i = 0; i < n; i++) {
            if (mengandungKata(data[i].nama, kunci) == 1) {
                ketemu++;
                printf("  %d. [ID %d] %s | %s | Rp ", ketemu, data[i].id, data[i].nama, data[i].kategori);
                cetakRupiah((long long)data[i].harga);
                printf(" | Stok: %d\n", data[i].stok);
            }
        }
    }

    if (ketemu == 0) {
        printf("  Data tidak ditemukan.\n");
    }
    free(data);
}

void lihatDanCariProduk() {
    int pilihan = 0;
    int n = 0;
    struct Produk *data = NULL;

    do {
        tampilkanJudul("LIHAT & CARI PRODUK");
        printf("  [1] Urut Nama A-Z (Bubble Sort)\n");
        printf("  [2] Urut Harga Termurah (Insertion Sort)\n");
        printf("  [3] Urut Stok Terbanyak (Selection Sort)\n");
        printf("  [4] Cari Produk Berdasarkan Nama (Binary Search)\n");
        printf("  [5] Kembali\n");
        printf("Pilih menu (1-5): ");
        pilihan = bacaPilihan(5);

        switch (pilihan) {
            case 1:
                data = muatSemuaProduk(&n);
                if (data != NULL) { urutkanProdukNamaAsc(data, n); }
                tampilkanDaftarProduk(data, n, "KATALOG - NAMA A-Z");
                free(data);
                break;
            case 2:
                data = muatSemuaProduk(&n);
                if (data != NULL) { urutkanProdukHargaAsc(data, n); }
                tampilkanDaftarProduk(data, n, "KATALOG - HARGA TERMURAH");
                free(data);
                break;
            case 3:
                data = muatSemuaProduk(&n);
                if (data != NULL) { urutkanProdukStokDesc(data, n); }
                tampilkanDaftarProduk(data, n, "KATALOG - STOK TERBANYAK");
                free(data);
                break;
            case 4:
                cariProdukUser();
                break;
            case 5:
                break;
            default:
                printf("[!] Pilihan tidak valid.\n");
                break;
        }
    } while (pilihan != 5);
}

// Menampilkan isi keranjang langsung dari keranjang.dat dan mengembalikan total harga
long long tampilkanKeranjang() {
    FILE *fp = fopen("keranjang.dat", "rb");
    struct Keranjang k;
    struct Produk p;
    long long total = 0;
    long long sub = 0;
    int no = 0;

    if (fp == NULL) {
        printf("  (Keranjang masih kosong)\n");
        return 0;
    }

    while (fread(&k, sizeof(struct Keranjang), 1, fp) == 1) {
        no++;
        if (cariProdukByIDFile(k.idProduk, &p) != -1) {
            sub = (long long)p.harga * (long long)k.jumlah;
            total = total + sub;
            printf("  %d. [ID %d] %s | %d x Rp ", no, p.id, p.nama, k.jumlah);
            cetakRupiah((long long)p.harga);
            printf(" = Rp ");
            cetakRupiah(sub);
            printf("\n");
        }
    }
    fclose(fp);

    if (no == 0) {
        printf("  (Keranjang masih kosong)\n");
    } else {
        printf("  Total Sementara: Rp ");
        cetakRupiah(total);
        printf("\n");
    }
    return total;
}

// Menambah item ke keranjang.dat mode "ab" (Tambah_item_ke_keranjang_.png)
void tambahItemKeranjang() {
    FILE *fp = NULL;
    struct Produk p;
    struct Keranjang k;
    int idPilih = 0;
    int jumlah = 0;
    int indeks = 0;
    int sudahAda = 0;

    tampilkanJudul("TAMBAH ITEM KE KERANJANG");
    fp = fopen("produk.dat", "rb");
    if (fp == NULL) {
        printf("[!] Belum ada produk tersedia.\n");
        return;
    }
    while (fread(&p, sizeof(struct Produk), 1, fp) == 1) {
        printf("  [ID %d] %s | Rp ", p.id, p.nama);
        cetakRupiah((long long)p.harga);
        printf(" | Stok: %d\n", p.stok);
    }
    fclose(fp);

    printf("Masukkan ID Produk: ");
    if (bacaAngka(&idPilih) == 0 || cariProdukByIDFile(idPilih, &p) == -1) {
        printf("[!] ID produk tidak ditemukan.\n");
        return;
    }
    if (p.stok <= 0) {
        printf("[!] Stok produk habis.\n");
        return;
    }

    printf("Masukkan jumlah beli (stok %d): ", p.stok);
    if (bacaAngka(&jumlah) == 0 || jumlah <= 0 || jumlah > p.stok) {
        printf("[!] Jumlah beli tidak valid.\n");
        return;
    }

    fp = fopen("keranjang.dat", "rb");
    if (fp != NULL) {
        while (fread(&k, sizeof(struct Keranjang), 1, fp) == 1) {
            if (k.idProduk == idPilih) {
                sudahAda = 1;
                break;
            }
            indeks++;
        }
        fclose(fp);
    }

    if (sudahAda == 1) {
        if (k.jumlah + jumlah > p.stok) {
            printf("[!] Total di keranjang melebihi stok.\n");
            return;
        }
        k.jumlah = k.jumlah + jumlah;
        fp = fopen("keranjang.dat", "rb+");
        if (fp != NULL) {
            fseek(fp, (long)indeks * (long)sizeof(struct Keranjang), SEEK_SET);
            fwrite(&k, sizeof(struct Keranjang), 1, fp);
            fflush(fp);
            fclose(fp);
            printf("Jumlah item di keranjang berhasil ditambah.\n");
        }
        return;
    }

    if (hitungRecord("keranjang.dat", sizeof(struct Keranjang)) >= 10) {
        printf("[!] Keranjang penuh (maks 10 jenis item).\n");
        return;
    }

    k.idProduk = p.id;
    strcpy(k.nama, p.nama);
    k.harga = p.harga;
    k.jumlah = jumlah;
    fp = fopen("keranjang.dat", "ab");
    if (fp != NULL) {
        fwrite(&k, sizeof(struct Keranjang), 1, fp);
        fclose(fp);
        printf("Produk berhasil ditambahkan ke keranjang.\n");
    }
}

void ubahJumlahKeranjang() {
    FILE *fp = fopen("keranjang.dat", "rb+");
    struct Keranjang k;
    struct Produk p;
    int idPilih = 0;
    int jumlahBaru = 0;
    int indeks = 0;
    int ketemu = 0;

    if (fp == NULL) {
        printf("[!] Keranjang masih kosong.\n");
        return;
    }

    printf("Masukkan ID Produk yang ingin diubah: ");
    if (bacaAngka(&idPilih) == 0) {
        fclose(fp);
        printf("[!] Input ID harus angka.\n");
        return;
    }

    while (fread(&k, sizeof(struct Keranjang), 1, fp) == 1) {
        if (k.idProduk == idPilih) {
            ketemu = 1;
            break;
        }
        indeks++;
    }
    if (ketemu == 0 || cariProdukByIDFile(idPilih, &p) == -1) {
        fclose(fp);
        printf("[!] Produk tidak ada di keranjang.\n");
        return;
    }

    printf("Masukkan jumlah baru (1 - %d): ", p.stok);
    if (bacaAngka(&jumlahBaru) == 0 || jumlahBaru <= 0 || jumlahBaru > p.stok) {
        fclose(fp);
        printf("[!] Jumlah tidak valid.\n");
        return;
    }

    k.jumlah = jumlahBaru;
    fseek(fp, (long)indeks * (long)sizeof(struct Keranjang), SEEK_SET);
    fwrite(&k, sizeof(struct Keranjang), 1, fp);
    fflush(fp);
    fclose(fp);
    printf("Jumlah item berhasil diubah.\n");
}

// Menghapus item keranjang memakai file sementara + remove() + rename() (Hapus_item.png)
void hapusItemKeranjang() {
    FILE *fpLama = fopen("keranjang.dat", "rb");
    FILE *fpBaru = NULL;
    struct Keranjang k;
    char target[50];
    int ditemukan = 0;
    int adaSisa = 0;

    if (fpLama == NULL) {
        printf("[!] Keranjang masih kosong.\n");
        return;
    }

    printf("Masukkan nama produk yang ingin dihapus: ");
    bacaTeks(target, (int)sizeof(target));
    fpBaru = fopen("keranjang_2.dat", "wb");
    if (fpBaru == NULL) {
        fclose(fpLama);
        return;
    }

    while (fread(&k, sizeof(struct Keranjang), 1, fpLama) == 1) {
        if (bandingkanTanpaCase(k.nama, target) == 0) {
            ditemukan = 1;
        } else {
            fwrite(&k, sizeof(struct Keranjang), 1, fpBaru);
            adaSisa = 1;
        }
    }
    fclose(fpLama);
    fclose(fpBaru);

    if (ditemukan == 0) {
        remove("keranjang_2.dat");
        printf("[!] Item tidak ditemukan di keranjang.\n");
        return;
    }

    remove("keranjang.dat");
    if (adaSisa == 1) {
        rename("keranjang_2.dat", "keranjang.dat");
    } else {
        remove("keranjang_2.dat");
    }
    printf("Item berhasil dihapus dari keranjang.\n");
}

void menuKeranjangBelanja() {
    int pilihan = 0;

    do {
        tampilkanJudul("KERANJANG BELANJA");
        tampilkanKeranjang();
        printf("--------------------------------------------------\n");
        printf("  [1] Tambah Item ke Keranjang\n");
        printf("  [2] Ubah Jumlah Item\n");
        printf("  [3] Hapus Item dari Keranjang\n");
        printf("  [4] Kembali\n");
        printf("Pilih menu (1-4): ");
        pilihan = bacaPilihan(4);

        switch (pilihan) {
            case 1: tambahItemKeranjang(); break;
            case 2: ubahJumlahKeranjang(); break;
            case 3: hapusItemKeranjang(); break;
            case 4: break;
            default: printf("[!] Pilihan tidak valid.\n"); break;
        }
    } while (pilihan != 4);
}
