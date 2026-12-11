# Pembagian File Kelompok DVends (7 Orang)

Program **DVends (Digital Vending Machine)** ini menggunakan **`struct`** (`struct User`, `struct Produk`, `struct Keranjang`, `struct Riwayat`), **file biner (`.dat`)** (`user.dat`, `produk.dat`, `riwayat.dat`) dengan `fopen` mode `"rb"` dan `"wb"`, `fread`, dan `fwrite` sesuai modul praktikum Daskom, serta hanya memakai **4 library standar C** (`stdio.h`, `string.h`, `stdbool.h`, `stdlib.h`).

## Struktur File

- `DVends_program.c` — **File gabungan tunggal** berisi keseluruhan program (format untuk pengumpulan final ke Daskom dengan nama `TF[Kelas]_Kelompok[X]_DVends.c`, tanpa `.exe`).

Pembagian 7 file `.c` (untuk dipelajari masing-masing anggota):

| Anggota | File | Bagian / Fungsi yang Dipelajari |
| :--- | :--- | :--- |
| **Anggota 1** | `main.c` | Definisi `struct`, utilitas layar LCD, `cetakRupiah()`, validasi input/tanggal, baca/tulis `.dat` (`while (fread(...) == 1)` & `fwrite`), `cadangkanFile()`, dan `main()`. |
| **Anggota 2** | `auth.c` | `cekUsernameSudahAda()` (Binary Search: `batasAwal`, `batasAkhir`, `titikTengah`), `registrasiUser()`, `loginUser()`, dan `loginAdmin()` (`kesempatan = 3`). |
| **Anggota 3** | `user_akun.c` | `menuUser()` (`if / else if`), `kelolaAkunUser()`, `lihatDetailAkunUser()`, `ubahPasswordUser()`, `lihatSaldoUser()`, dan `topUpSaldoUser()`. |
| **Anggota 4** | `user_produk_keranjang.c` | Bubble Sort `struct Produk` (`urutkanProdukNamaAsc`, `urutkanProdukHargaAsc`, `urutkanProdukStokDesc`), Sequential Search (`cariProdukBerdasarkanNamaUser`), dan keranjang (`menuKeranjangBelanja`, tambah/ubah/hapus item). |
| **Anggota 5** | `user_transaksi.c` | `checkoutPembelian()` (cek stok, bayar tunai, kembalian, potong stok, cetak struk, simpan `riwayat.dat`), `konversiMataUang()` (`totalIDR`, `kursUSD`, `hasilUSD`), dan `riwayatPembelianUser()`. |
| **Anggota 6** | `admin_produk.c` | `menuAdmin()`, `kelolaProdukAdmin()` (lihat, tambah, ubah, hapus `struct Produk`), `kelolaStokAdmin()`, dan `pengelolaanDataProdukAdmin()` (Selection Sort ID & Bubble Sort). |
| **Anggota 7** | `admin_user_laporan.c` | `cariAkunUserAdmin()`, `kelolaAkunUserAdmin()` (lihat & hapus akun user), dan `laporanPenjualanAdmin()` (`riwayat[i].total` & `totalPendapatan`). |

## Cara Compile & Menjalankan

- **Versi 1 file (untuk demo / pengumpulan):**
  ```powershell
  gcc -Wall -Wextra DVends_program.c -o dvends.exe
  .\dvends.exe
  ```
- **Versi 7 file terpisah (untuk belajar per anggota):**
  ```powershell
  gcc -Wall -Wextra main.c auth.c user_akun.c user_produk_keranjang.c user_transaksi.c admin_produk.c admin_user_laporan.c -o dvends.exe
  .\dvends.exe
  ```

## Akun Default Admin
- **Username**: `admin`
- **Password**: `admin123`
