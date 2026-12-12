// Bagian Anggota 2: Registrasi User, Cek Username (Binary Search), Login User & Login Admin

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct User {
    char nama[50];
    char username[30];
    char password[30];
    int saldo;
};

void tampilkanJudul(const char judul[]);
void bacaTeks(char teks[], int ukuran);
int bandingkanTanpaCase(const char a[], const char b[]);
struct User *muatSemuaUser(int *jumlah);
void menuUser(const char username[]);
void menuAdmin();

void urutkanUserInsertionSort(struct User *daftarUser, int jumlahUser);
int cekUsernameSudahAda(const char username[]);
void registrasiUser();
void loginUser();
void loginAdmin();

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
