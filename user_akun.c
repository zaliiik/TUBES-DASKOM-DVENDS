// Anggota 3: Menu User & Kelola Akun User

#include <stdio.h>
#include <string.h>
#include "dvends.h"

void menuUser(char usernameLogin[]) {
    char usernameAktif[30];
    int totalTerakhir = 0;
    int pilihan;

    strcpy(usernameAktif, usernameLogin);
    remove(FILE_KERANJANG);

    do {
        tampilkanHeader("MENU USER");
        printf("Login sebagai: %s\n", usernameAktif);
        printf("--------------------------------------------------\n");
        printf("1. Kelola Akun\n");
        printf("2. Melihat dan Mencari Produk\n");
        printf("3. Keranjang Belanja\n");
        printf("4. Checkout\n");
        printf("5. Konversi Mata Uang\n");
        printf("6. Riwayat Pembelian\n");
        printf("7. Logout\n");
        printf("--------------------------------------------------\n");
        pilihan = -1;
        printf("Masukkan pilihan: ");
        scanf("%d", &pilihan);
        while (getchar() != '\n');

        switch (pilihan) {
            case 1:
                kelolaAkunUser(usernameAktif);
                break;
            case 2:
                lihatDanCariProduk();
                break;
            case 3:
                menuKeranjangBelanja();
                break;
            case 4:
                checkoutPembelian(usernameAktif, &totalTerakhir);
                break;
            case 5:
                konversiMataUang(totalTerakhir);
                break;
            case 6:
                riwayatPembelianUser(usernameAktif);
                break;
            case 7:
                remove(FILE_KERANJANG);
                printf("\nLogout Berhasil!\n");
                break;
            default:
                printf("\nPilihan Tidak Valid!\n");
                break;
        }
    } while (pilihan != 7);
}

void kelolaAkunUser(char usernameLogin[]) {
    int pilihan;

    do {
        tampilkanHeader("KELOLA AKUN USER");
        printf("1. Lihat Profil & Saldo\n");
        printf("2. Ubah Username\n");
        printf("3. Ubah Password\n");
        printf("4. Top-up Saldo\n");
        printf("5. Kembali ke Menu User\n");
        printf("--------------------------------------------------\n");
        pilihan = -1;
        printf("Masukkan pilihan: ");
        scanf("%d", &pilihan);
        while (getchar() != '\n');

        switch (pilihan) {
            case 1:
                lihatProfilUser(usernameLogin);
                break;
            case 2:
                ubahUsernameUser(usernameLogin);
                break;
            case 3:
                ubahPasswordUser(usernameLogin);
                break;
            case 4:
                topUpSaldoUser(usernameLogin);
                break;
            case 5:
                break;
            default:
                printf("\nPilihan tidak valid!\n");
                break;
        }
    } while (pilihan != 5);
}

void lihatProfilUser(char usernameLogin[]) {
    User daftarUser[MAX_USERS];
    int jumlahUser = bacaSemuaUser(daftarUser);
    int idx;

    urutkanUserByUsername(daftarUser, jumlahUser);
    idx = cekUsernameBinarySearch(daftarUser, jumlahUser, usernameLogin);

    tampilkanHeader("PROFIL AKUN USER");
    if (idx != -1) {
        printf("Nama     : %s\n", daftarUser[idx].nama);
        printf("Username : %s\n", daftarUser[idx].username);
        printf("Saldo    : Rp %d\n", daftarUser[idx].saldo);
    } else {
        printf("Data akun tidak ditemukan.\n");
    }
}

void ubahUsernameUser(char usernameLogin[]) {
    User daftarUser[MAX_USERS];
    int jumlahUser = bacaSemuaUser(daftarUser);
    char usernameBaru[30];
    int idx;

    tampilkanHeader("UBAH USERNAME");
    urutkanUserByUsername(daftarUser, jumlahUser);
    idx = cekUsernameBinarySearch(daftarUser, jumlahUser, usernameLogin);

    if (idx == -1) {
        printf("Akun tidak ditemukan.\n");
        return;
    }

    printf("Masukkan username baru: ");
    scanf(" %[^\n]", usernameBaru);

    if (cekUsernameBinarySearch(daftarUser, jumlahUser, usernameBaru) != -1) {
        printf("Username tidak valid / sudah dipakai!\n");
        return;
    }

    strcpy(daftarUser[idx].username, usernameBaru);
    simpanSemuaUser(daftarUser, jumlahUser);
    strcpy(usernameLogin, usernameBaru);

    printf("\nUsername berhasil diubah!\n");
}

void ubahPasswordUser(char usernameLogin[]) {
    User daftarUser[MAX_USERS];
    int jumlahUser = bacaSemuaUser(daftarUser);
    char passwordLama[30];
    char passwordBaru[30];
    int idx;

    tampilkanHeader("UBAH PASSWORD USER");
    urutkanUserByUsername(daftarUser, jumlahUser);
    idx = cekUsernameBinarySearch(daftarUser, jumlahUser, usernameLogin);

    if (idx == -1) {
        printf("Username tidak ditemukan.\n");
        return;
    }

    printf("Masukkan Password Lama : ");
    scanf(" %[^\n]", passwordLama);

    if (strcmp(daftarUser[idx].password, passwordLama) != 0) {
        printf("\nPassword lama salah!\n");
        return;
    }

    printf("Masukkan Password Baru : ");
    scanf(" %[^\n]", passwordBaru);

    strcpy(daftarUser[idx].password, passwordBaru);
    simpanSemuaUser(daftarUser, jumlahUser);

    printf("\nPassword berhasil diubah dan disimpan ke file user!\n");
}

void topUpSaldoUser(char usernameLogin[]) {
    User daftarUser[MAX_USERS];
    int jumlahUser = bacaSemuaUser(daftarUser);
    int nominal;
    int idx;

    tampilkanHeader("TOP-UP SALDO USER");
    urutkanUserByUsername(daftarUser, jumlahUser);
    idx = cekUsernameBinarySearch(daftarUser, jumlahUser, usernameLogin);

    if (idx == -1) {
        printf("Akun tidak ditemukan.\n");
        return;
    }

    printf("Saldo saat ini      : Rp %d\n", daftarUser[idx].saldo);
    printf("Masukkan nominal Rp (tanpa titik/koma): ");
    if (scanf("%d", &nominal) != 1) {
        while (getchar() != '\n');
        printf("\nNominal tidak valid! Masukkan angka tanpa titik/koma.\n");
        return;
    }
    if (getchar() != '\n') {
        while (getchar() != '\n');
        printf("\nNominal tidak valid! Masukkan angka tanpa titik/koma.\n");
        return;
    }

    if (nominal > 0) {
        daftarUser[idx].saldo = daftarUser[idx].saldo + nominal;
        simpanSemuaUser(daftarUser, jumlahUser);
        printf("\nTop-up berhasil!\n");
        printf("Saldo terbaru Anda  : Rp %d\n", daftarUser[idx].saldo);
    } else {
        printf("\nNominal tidak valid!\n");
    }
}
