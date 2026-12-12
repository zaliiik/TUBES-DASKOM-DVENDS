// DVends - Digital Vending Machine System
// Program Konsol Satu File (Struct, Pointer, Rekursif, Sorting, Searching & File Biner .dat)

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

// ==================== DEKLARASI PROTOTIPE FUNGSI ====================

// Prototipe Anggota 1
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

// Prototipe Anggota 2
void urutkanUserInsertionSort(struct User *daftarUser, int jumlahUser);
int cekUsernameSudahAda(const char username[]);
void registrasiUser();
void loginUser();
void loginAdmin();

// Prototipe Anggota 3
void profilUser(const char username[]);
void ubahPasswordUser(const char username[]);
void topUpSaldoUser(const char username[]);
void kelolaAkunUser(const char username[]);
void menuUser(const char username[]);

// Prototipe Anggota 4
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

// Prototipe Anggota 5
void checkoutPembelian(const char username[], long long *totalTerakhir);
void konversiMataUang(long long totalTerakhir);
void riwayatPembelianUser(const char username[]);

// Prototipe Anggota 6
void urutkanProdukIDAsc(struct Produk *data, int n);
void tambahProdukAdmin();
void ubahProdukAdmin();
void hapusProdukAdmin();
void daftarProdukAdmin();
void kelolaStokAdmin();
void kelolaProdukAdmin();
void menuAdmin();

// Prototipe Anggota 7
void tampilkanSemuaUserAdmin();
void cariAkunUserAdmin();
void hapusAkunUserAdmin();
void kelolaAkunUserAdmin();
void laporanPenjualanAdmin();

// ==================== IMPLEMENTASI PROGRAM ====================

// Bagian Anggota 1: Struct Data, Utilitas Input, Rupiah Rekursif, Helper File Biner & Menu Utama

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

// Bagian Anggota 2: Registrasi User, Cek Username (Binary Search), Login User & Login Admin

// Insertion Sort mengurutkan user berdasarkan username A-Z agar Binary Search akurat
void urutkanUserInsertionSort(struct User *daftarUser, int jumlahUser) {
    int i, j;
    struct User sisip;

    for (i = 1; i < jumlahUser; i++) {
        sisip = daftarUser[i];
        j = i;
        while (j > 0 && bandingkanTanpaCase(sisip.username, daftarUser[j - 1].username) < 0) {
            daftarUser[j] = daftarUser[j - 1];
            j--;
        }
        daftarUser[j] = sisip;
    }
}

// Binary Search mengecek apakah username sudah ada di user.dat (Cek_username_.png)
int cekUsernameSudahAda(const char username[]) {
    int jumlahUser = 0;
    struct User *daftarUser = muatSemuaUser(&jumlahUser);
    int batasAwal = 0;
    int batasAkhir = jumlahUser - 1;
    int titikTengah = 0;
    int ditemukan = 0;
    int banding = 0;

    if (daftarUser == NULL) {
        return 0;
    }
    while (batasAwal <= batasAkhir && ditemukan == 0) {
        titikTengah = (batasAwal + batasAkhir) / 2;
        banding = bandingkanTanpaCase(daftarUser[titikTengah].username, username);
        if (banding == 0) {
            ditemukan = 1;
        } else if (banding < 0) {
            batasAwal = titikTengah + 1;
        } else {
            batasAkhir = titikTengah - 1;
        }
    }
    free(daftarUser);
    return ditemukan;
}

// Registrasi user baru memakai struct + mode append binary "ab" (Registrasi_.png)
void registrasiUser() {
    FILE *fp = NULL;
    struct User u;
    struct User *daftarUser = NULL;
    int jumlahUser = 0;
    int i;

    tampilkanJudul("REGISTRASI USER");
    printf("Nama Lengkap : ");
    bacaTeks(u.nama, (int)sizeof(u.nama));
    printf("Username     : ");
    bacaTeks(u.username, (int)sizeof(u.username));
    printf("Password     : ");
    bacaTeks(u.password, (int)sizeof(u.password));

    if (u.nama[0] == '\0' || u.username[0] == '\0' || u.password[0] == '\0') {
        printf("\n[!] Nama, username, dan password tidak boleh kosong.\n");
        return;
    }
    if (strchr(u.username, ' ') != NULL || strchr(u.password, ' ') != NULL) {
        printf("\n[!] Username dan password tidak boleh mengandung spasi.\n");
        return;
    }
    if (bandingkanTanpaCase(u.username, "admin") == 0) {
        printf("\n[!] Username tersebut tidak dapat digunakan.\n");
        return;
    }
    if (cekUsernameSudahAda(u.username) == 1) {
        printf("\n[!] Username tidak tersedia.\n");
        return;
    }

    u.saldo = 0;
    fp = fopen("user.dat", "ab");
    if (fp == NULL) {
        printf("\n[!] Gagal membuka user.dat.\n");
        return;
    }
    fwrite(&u, sizeof(struct User), 1, fp);
    fclose(fp);

    // Menjaga urutan user.dat dengan Insertion Sort untuk Binary Search
    daftarUser = muatSemuaUser(&jumlahUser);
    if (daftarUser != NULL && jumlahUser > 1) {
        urutkanUserInsertionSort(daftarUser, jumlahUser);
        fp = fopen("user.dat", "wb");
        if (fp != NULL) {
            for (i = 0; i < jumlahUser; i++) {
                fwrite(&daftarUser[i], sizeof(struct User), 1, fp);
            }
            fclose(fp);
        }
    }
    free(daftarUser);

    printf("\nRegistrasi berhasil! Saldo awal Rp 0.\n");
}

// Login user maksimal 3x kesempatan memakai fread() dan rewind() (Login_user_.png)
void loginUser() {
    FILE *fp = fopen("user.dat", "rb");
    struct User u;
    char username[30];
    char password[30];
    int kesempatan = 3;
    int berhasil = 0;

    tampilkanJudul("LOGIN USER");
    if (fp == NULL || fread(&u, sizeof(struct User), 1, fp) != 1) {
        if (fp != NULL) {
            fclose(fp);
        }
        printf("\n[!] Belum ada akun terdaftar.\n");
        return;
    }

    while (kesempatan > 0 && berhasil == 0) {
        printf("\nSisa kesempatan: %d\n", kesempatan);
        printf("Username : ");
        bacaTeks(username, (int)sizeof(username));
        printf("Password : ");
        bacaTeks(password, (int)sizeof(password));

        rewind(fp);
        while (fread(&u, sizeof(struct User), 1, fp) == 1) {
            if (bandingkanTanpaCase(u.username, username) == 0 && strcmp(u.password, password) == 0) {
                berhasil = 1;
                break;
            }
        }

        if (berhasil == 1) {
            fclose(fp);
            remove("keranjang.dat");
            printf("\nLogin Berhasil! Selamat datang, %s.\n", u.nama);
            menuUser(u.username);
        } else {
            kesempatan--;
            if (kesempatan > 0) {
                printf("[!] Login salah. Sisa kesempatan: %d kali.\n", kesempatan);
            } else {
                fclose(fp);
                printf("[!] Login Gagal. Kesempatan habis.\n");
            }
        }
    }
}

// Login admin maksimal 3x kesempatan (Login_admin_.png)
void loginAdmin() {
    char namaAdmin[30];
    char password[30];
    int kesempatan = 3;
    int berhasil = 0;

    tampilkanJudul("LOGIN ADMIN");
    while (kesempatan > 0 && berhasil == 0) {
        printf("\nSisa kesempatan: %d\n", kesempatan);
        printf("Nama Admin : ");
        bacaTeks(namaAdmin, (int)sizeof(namaAdmin));
        printf("Password   : ");
        bacaTeks(password, (int)sizeof(password));

        if (strcmp(namaAdmin, "admin") == 0 && strcmp(password, "admin123") == 0) {
            berhasil = 1;
            printf("\nLogin Berhasil!\n");
            menuAdmin();
        } else {
            kesempatan--;
            if (kesempatan > 0) {
                printf("[!] Login admin salah. Sisa kesempatan: %d kali.\n", kesempatan);
            } else {
                printf("[!] Kesempatan Habis.\n");
            }
        }
    }
}

// Bagian Anggota 3: Profile User, Ubah Password, Top-up Saldo, Kelola Akun & Menu User

// Menampilkan profile user langsung dari struct memakai operator pointer -> (Profile_user.png)
void profilUser(const char username[]) {
    struct User u;
    struct User *ptr = &u;
    double saldoUSD = 0.0;

    tampilkanJudul("PROFILE USER");
    if (cariUserDiFile(username, &u) == -1) {
        printf("[!] Akun tidak ditemukan.\n");
        return;
    }

    saldoUSD = (double)ptr->saldo / 18390.0;
    printf("Nama     : %s\n", ptr->nama);
    printf("Username : %s\n", ptr->username);
    printf("Saldo    : Rp ");
    cetakRupiah((long long)ptr->saldo);
    printf(" ($ %.2f)\n", saldoUSD);
}

// Mengubah password langsung di file user.dat dengan "rb+" dan fseek() (Ubah_password.png)
void ubahPasswordUser(const char username[]) {
    FILE *fp = NULL;
    struct User u;
    char passwordLama[30];
    char passwordBaru[30];
    char konfirmasiPassword[30];
    int indeks = cariUserDiFile(username, &u);

    tampilkanJudul("UBAH PASSWORD");
    if (indeks == -1) {
        printf("[!] Akun tidak ditemukan.\n");
        return;
    }

    printf("Password Lama        : ");
    bacaTeks(passwordLama, (int)sizeof(passwordLama));
    if (strcmp(u.password, passwordLama) != 0) {
        printf("[!] Password lama salah.\n");
        return;
    }

    printf("Password Baru        : ");
    bacaTeks(passwordBaru, (int)sizeof(passwordBaru));
    if (passwordBaru[0] == '\0' || strchr(passwordBaru, ' ') != NULL) {
        printf("[!] Password baru tidak valid.\n");
        return;
    }
    if (strcmp(passwordBaru, passwordLama) == 0) {
        printf("[!] Password baru tidak boleh sama dengan password lama.\n");
        return;
    }

    printf("Ulangi Password Baru : ");
    bacaTeks(konfirmasiPassword, (int)sizeof(konfirmasiPassword));
    if (strcmp(passwordBaru, konfirmasiPassword) != 0) {
        printf("[!] Konfirmasi password tidak cocok.\n");
        return;
    }

    strcpy(u.password, passwordBaru);
    fp = fopen("user.dat", "rb+");
    if (fp != NULL) {
        fseek(fp, (long)indeks * (long)sizeof(struct User), SEEK_SET);
        fwrite(&u, sizeof(struct User), 1, fp);
        fflush(fp);
        fclose(fp);
        printf("\nPassword berhasil diperbarui.\n");
    }
}

// Menambah saldo langsung di user.dat memakai "rb+" dan fseek() (Top_up_saldo_user.png)
void topUpSaldoUser(const char username[]) {
    FILE *fp = NULL;
    struct User u;
    int nominal = 0;
    int indeks = cariUserDiFile(username, &u);

    tampilkanJudul("TOP-UP SALDO");
    if (indeks == -1) {
        printf("[!] Akun tidak ditemukan.\n");
        return;
    }

    printf("Saldo saat ini : Rp ");
    cetakRupiah((long long)u.saldo);
    printf("\nMasukkan nominal Top-up (Rp): ");
    if (bacaAngka(&nominal) == 0 || nominal <= 0 || nominal > 100000000 || u.saldo > 100000000 - nominal) {
        printf("[!] Nominal tidak valid (maks saldo Rp 100.000.000).\n");
        return;
    }

    u.saldo = u.saldo + nominal;
    fp = fopen("user.dat", "rb+");
    if (fp != NULL) {
        fseek(fp, (long)indeks * (long)sizeof(struct User), SEEK_SET);
        fwrite(&u, sizeof(struct User), 1, fp);
        fflush(fp);
        fclose(fp);
        printf("Top-up berhasil! Saldo terbaru: Rp ");
        cetakRupiah((long long)u.saldo);
        printf("\n");
    }
}

// Submenu kelola akun memakai if / else if (Kelola_akun_utama_user.png)
void kelolaAkunUser(const char username[]) {
    int pilihanMenu = 0;

    do {
        tampilkanJudul("KELOLA AKUN USER");
        printf("  [1] Profile User (Detail & Saldo)\n");
        printf("  [2] Ubah Password\n");
        printf("  [3] Top-up Saldo\n");
        printf("  [4] Kembali ke Menu User\n");
        printf("Pilih menu (1-4): ");
        pilihanMenu = bacaPilihan(4);

        if (pilihanMenu == 1) {
            profilUser(username);
        } else if (pilihanMenu == 2) {
            ubahPasswordUser(username);
        } else if (pilihanMenu == 3) {
            topUpSaldoUser(username);
        } else if (pilihanMenu != 4) {
            printf("[!] Pilihan tidak valid.\n");
        }
    } while (pilihanMenu != 4);
}

// Menu utama pembeli (Menu_user.png)
void menuUser(const char username[]) {
    long long totalTerakhir = 0;
    int pilihanMenu = 0;

    do {
        tampilkanJudul("MENU USER (PEMBELI)");
        printf("  Akun: %s | Keranjang: %d item\n",
               username, hitungRecord("keranjang.dat", sizeof(struct Keranjang)));
        printf("--------------------------------------------------\n");
        printf("  [1] Kelola Akun\n");
        printf("  [2] Lihat & Cari Produk\n");
        printf("  [3] Keranjang Belanja\n");
        printf("  [4] Checkout Pembelian\n");
        printf("  [5] Konversi Mata Uang\n");
        printf("  [6] Riwayat Pembelian\n");
        printf("  [7] Logout\n");
        printf("Pilih menu (1-7): ");
        pilihanMenu = bacaPilihan(7);

        switch (pilihanMenu) {
            case 1: kelolaAkunUser(username); break;
            case 2: lihatDanCariProduk(); break;
            case 3: menuKeranjangBelanja(); break;
            case 4: checkoutPembelian(username, &totalTerakhir); break;
            case 5: konversiMataUang(totalTerakhir); break;
            case 6: riwayatPembelianUser(username); break;
            case 7:
                remove("keranjang.dat");
                printf("\nLogout Berhasil.\n");
                break;
            default:
                printf("[!] Pilihan tidak valid.\n");
                break;
        }
    } while (pilihanMenu != 7);
}

// Bagian Anggota 4: Katalog Produk (Sorting & Binary Search) & Keranjang Belanja (keranjang.dat)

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

// Bagian Anggota 5: Checkout Pembelian, Struk, Konversi Mata Uang & Riwayat Pembelian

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

// Bagian Anggota 6: Kelola Produk (Tambah, Ubah, Hapus remove/rename, Sorting, Stok) & Menu Admin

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

// Bagian Anggota 7: Manajemen Akun User (remove/rename) & Laporan Penjualan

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
