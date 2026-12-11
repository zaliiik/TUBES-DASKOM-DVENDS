// Bagian Anggota 6: Menu Admin, Kelola Produk, Kelola Stok & Sorting Inventaris

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAKS_PRODUK 100
#define MAKS_HARGA  500000
#define MAKS_STOK   200

struct Produk {
    int id;
    char nama[50];
    char kategori[30];
    int harga;
    int stok;
};

void tampilkanGarisBatas();
void tampilkanGarisTipis();
void tampilkanHeader(char judul[]);
void cetakRupiah(int angka);
bool bacaBarisAman(char teks[], int ukuran);
int bacaPilihanMenu(int nilaiKeluar);
bool teksKosong(char teks[]);
int bacaProduk(struct Produk daftarProduk[]);
void simpanProduk(struct Produk daftarProduk[], int jumlahProduk);
int cariIndeksProdukByID(struct Produk daftarProduk[], int jumlahProduk, int idCari);
void urutkanProdukNamaAsc(struct Produk daftarProduk[], int jumlahProduk);
void urutkanProdukHargaAsc(struct Produk daftarProduk[], int jumlahProduk);
void urutkanProdukStokDesc(struct Produk daftarProduk[], int jumlahProduk);
void tampilkanDaftarProduk(struct Produk daftarProduk[], int jumlahProduk, char keterangan[]);
void cariAkunUserAdmin();
void kelolaAkunUserAdmin();
void laporanPenjualanAdmin();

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
