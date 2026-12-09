# Pembagian File Kelompok DVends (7 Orang)

Program **DVends (Digital Vending Machine)** ini menggunakan penyimpanan **file binary (`.bin`)** dengan fungsi `fopen` mode `"rb"`, `"wb"`, `"ab"`, serta `fread` dan `fwrite` (tidak menggunakan file `.txt`), dan mengikuti alur flowchart yang telah dibuat.

## Daftar File & Pembagian 7 Anggota

File header bersama (dibaca semua anggota):
- `dvends.h` — Berisi definisi `struct` (`User`, `Produk`, `ItemKeranjang`, `Riwayat`), konstanta nama file binary, kurs USD (`18392`), dan deklarasi fungsi.

Pembagian 7 file `.c` (1 file per anggota):

| Anggota | File | Materi / Flowchart yang Dipelajari |
| :--- | :--- | :--- |
| **Anggota 1** | `main.c` | `flowchart_utama.png`, fungsi `main()`, inisialisasi katalog awal ke `produk.bin`, utilitas input/tampilan LCD, serta fungsi baca/tulis file binary (`users.bin`, `produk.bin`, `riwayat.bin`, `keranjang.bin`). |
| **Anggota 2** | `auth.c` | `registrasi_.png`, `cek_user_name_.png` (Sorting + Binary Search username), `login_user_.png` (maks 3x kesempatan), dan `login_admin_.png` (maks 3x kesempatan). |
| **Anggota 3** | `user_akun.c` | `menu_user.png`, `kelola_akun_utama_user.png` (Lihat Profil, Ubah Username), `ubah_password.png` (Binary Search username), dan `top_up_saldo_user.png`. |
| **Anggota 4** | `user_produk_keranjang.c` | `Melihat_dan_mencari_item.png` (Bubble Sort nama produk + Sequential Search), `keranjang_belanja_.png`, `tambah_item_ke_keranjang_.png` (append binary `"ab"`), ubah jumlah, dan `Hapus_item.png` (hapus via file temporary binary). |
| **Anggota 5** | `user_transaksi.c` | `cek_out_pembelian.png` (validasi keranjang, stok, pembayaran Saldo/Tunai, potong stok, simpan `riwayat.bin`, cetak struk), `konversi_mata_uang.png` (IDR ke USD kurs `18392`), dan `Riwayat_Pembelian.png`. |
| **Anggota 6** | `admin_produk.c` | `menu_admin.png`, Kelola Produk (Tambah, Edit, Hapus), Kelola Stok Produk (Tambah/Kurangi stok), dan Pengelolaan Data Produk dengan Algoritma Sorting (ID, Nama, Harga, Stok). |
| **Anggota 7** | `admin_user_laporan.c` | `manajeman_akun_user.png` (Lihat & Hapus akun user), Cari Akun User berdasarkan username, dan `riwayar_penjualan_.png` (Laporan riwayat penjualan & total pendapatan). |

## Cara Compile & Menjalankan

Jalankan perintah berikut di terminal (PowerShell / CMD) pada folder project:

```powershell
gcc -Wall -Wextra -o dvends.exe main.c auth.c user_akun.c user_produk_keranjang.c user_transaksi.c admin_produk.c admin_user_laporan.c
.\dvends.exe
```

## Akun Default Admin
- **Username**: `admin`
- **Password**: `admin123`

> **Catatan Pengumpulan Tubes:** Saat pengumpulan akhir ke Daskom, jangan sertakan file `.exe` (sesuai ketentuan tubes). Jika asisten meminta format 1 file `.c`, isi dari `dvends.h` dan ketujuh file `.c` bisa digabungkan berurutan ke satu file.
