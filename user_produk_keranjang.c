// Bagian Anggota 4: Katalog Produk (Sorting & Searching) & Keranjang Belanja

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAKS_PRODUK    100
#define MAKS_KERANJANG 10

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

void tampilkanGarisBatas();
void tampilkanGarisTipis();
void tampilkanHeader(char judul[]);
void cetakRupiah(int angka);
bool bacaBarisAman(char teks[], int ukuran);
int bacaPilihanMenu(int nilaiKeluar);
bool teksKosong(char teks[]);
bool mengandungTeks(char teks[], char kunci[]);
int bacaProduk(struct Produk daftarProduk[]);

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
