// Anggota 2: Registrasi, Cek Username Binary Search & Login

#include <stdio.h>
#include <string.h>
#include "dvends.h"

void urutkanUserByUsername(User daftar[], int jumlah) {
    int i, j;
    User temp;

    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - 1 - i; j++) {
            if (strcmp(daftar[j].username, daftar[j + 1].username) > 0) {
                temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }
}

int cekUsernameBinarySearch(User daftar[], int jumlah, char username[]) {
    int batasAwal = 0;
    int batasAkhir = jumlah - 1;
    int titikTengah;
    int ditemukan = -1;

    while (batasAwal <= batasAkhir) {
        titikTengah = (batasAwal + batasAkhir) / 2;

        if (strcmp(username, daftar[titikTengah].username) == 0) {
            ditemukan = titikTengah;
            break;
        } else if (strcmp(username, daftar[titikTengah].username) < 0) {
            batasAkhir = titikTengah - 1;
        } else {
            batasAwal = titikTengah + 1;
        }
    }

    return ditemukan;
}

void registrasiUser() {
    User userBaru;
    User daftarUser[MAX_USERS];
    int jumlahUser;
    FILE *fp;

    tampilkanHeader("REGISTRASI USER");

    printf("Masukkan Nama     : ");
    scanf(" %[^\n]", userBaru.nama);
    printf("Masukkan Username : ");
    scanf(" %[^\n]", userBaru.username);
    printf("Masukkan Password : ");
    scanf(" %[^\n]", userBaru.password);
    userBaru.saldo = 0;

    jumlahUser = bacaSemuaUser(daftarUser);
    urutkanUserByUsername(daftarUser, jumlahUser);

    if (cekUsernameBinarySearch(daftarUser, jumlahUser, userBaru.username) != -1) {
        printf("\nUsername tidak tersedia (sudah digunakan)!\n");
        return;
    }

    fp = fopen(FILE_USERS, "ab");
    if (fp == NULL) {
        printf("\nGagal membuka file user!\n");
        return;
    }

    fwrite(&userBaru, sizeof(User), 1, fp);
    fclose(fp);

    printf("\nUsername bisa dipakai. Registrasi berhasil!\n");
}

void loginUser() {
    char username[30];
    char password[30];
    User u;
    int kesempatan = 3;
    int berhasil = 0;
    FILE *fp;

    tampilkanHeader("LOGIN USER");

    fp = fopen(FILE_USERS, "rb");
    if (fp == NULL) {
        printf("\nBelum ada akun terdaftar. Silakan registrasi dulu.\n");
        return;
    }

    while (kesempatan > 0) {
        berhasil = 0;
        printf("\nMasukkan Username : ");
        scanf(" %[^\n]", username);
        printf("Masukkan Password : ");
        scanf(" %[^\n]", password);

        rewind(fp);
        while (fread(&u, sizeof(User), 1, fp) == 1) {
            if (strcmp(u.username, username) == 0 && strcmp(u.password, password) == 0) {
                berhasil = 1;
                break;
            }
        }

        if (berhasil == 1) {
            printf("\nLogin Berhasil! Selamat datang, %s.\n", u.nama);
            fclose(fp);
            menuUser(u.username);
            return;
        } else {
            kesempatan--;
            if (kesempatan > 0) {
                printf("Username/Password salah! Sisa kesempatan: %d\n", kesempatan);
            } else {
                printf("\nLogin Gagal! Kesempatan habis.\n");
            }
        }
    }

    fclose(fp);
}

void loginAdmin() {
    char namaAdmin[30];
    char password[30];
    int kesempatan = 3;

    tampilkanHeader("LOGIN ADMIN");

    while (kesempatan > 0) {
        printf("\nMasukkan Nama Admin : ");
        scanf(" %[^\n]", namaAdmin);
        printf("Masukkan Password   : ");
        scanf(" %[^\n]", password);

        if (strcmp(namaAdmin, ADMIN_USER) == 0 && strcmp(password, ADMIN_PASS) == 0) {
            printf("\nLogin Berhasil!\n");
            menuAdmin();
            return;
        } else {
            kesempatan--;
            if (kesempatan > 0) {
                printf("Nama admin/Password salah! Sisa kesempatan: %d\n", kesempatan);
            } else {
                printf("\nKesempatan Habis! Kembali ke Menu Utama.\n");
            }
        }
    }
}
