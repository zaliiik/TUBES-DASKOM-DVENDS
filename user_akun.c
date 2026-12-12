// Bagian Anggota 3: Profile User, Ubah Password, Top-up Saldo, Kelola Akun & Menu User

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct User {
    char nama[50];
    char username[30];
    char password[30];
    int saldo;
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
int hitungRecord(const char namaFile[], size_t ukuran);
int cariUserDiFile(const char username[], struct User *hasil);

void lihatDanCariProduk();
void menuKeranjangBelanja();
void checkoutPembelian(const char username[], long long *totalTerakhir);
void konversiMataUang(long long totalTerakhir);
void riwayatPembelianUser(const char username[]);

void profilUser(const char username[]);
void ubahPasswordUser(const char username[]);
void topUpSaldoUser(const char username[]);
void kelolaAkunUser(const char username[]);
void menuUser(const char username[]);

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
