// Bagian Anggota 2: Registrasi User, Login User & Login Admin

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAKS_USER  100
#define ADMIN_USER "admin"
#define ADMIN_PASS "admin123"

struct User {
    char nama[50];
    char username[30];
    char password[30];
    int saldo;
};

void tampilkanGarisBatas();
void tampilkanGarisTipis();
void tampilkanHeader(char judul[]);
bool bacaBarisAman(char teks[], int ukuran);
bool teksKosong(char teks[]);
bool cekTeksMengandungSpasi(char teks[]);
int bacaUser(struct User daftarUser[]);
void simpanUser(struct User daftarUser[], int jumlahUser);
void menuUser(char username[]);
void menuAdmin();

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
