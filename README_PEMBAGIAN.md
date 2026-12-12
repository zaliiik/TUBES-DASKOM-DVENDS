# Pembagian File Kelompok DVends (7 Orang)

Program **DVends (Digital Vending Machine)** ini ringkas, langsung memakai **`struct`** + **file biner `.dat`** (`user.dat`, `produk.dat`, `keranjang.dat`, `riwayat.dat`), dan sepenuhnya berada dalam cakupan **modul praktikum Daskom** (`stdio.h`, `string.h`, `stdlib.h`, `ctype.h`; tanpa `#define`, tanpa `<stdbool.h>`, tanpa `system()`, tanpa array statis besar).

## Struktur File

- `DVends_program.c` — **File gabungan tunggal** (Prototipe -> `int main()` -> Anggota 1 s.d. Anggota 7) untuk pengumpulan (`TF[Kelas]_Kelompok[X]_DVends.c`, tanpa `.exe`).

Pembagian 7 file `.c`:

| Anggota | File | Fungsi & Materi Modul yang Dipelajari |
| :--- | :--- | :--- |
| **Anggota 1** | `main.c` | 4 `struct`, `int main()` (`switch`), `cetakRupiah()` (rekursif), `bacaTeks()`/`bacaAngka()`, `cariUserDiFile()`/`cariProdukByIDFile()` (Sequential Search di `.dat`), dan `muatSemuaUser()`/`muatSemuaProduk()` (`malloc`). |
| **Anggota 2** | `auth.c` | `urutkanUserInsertionSort()` (Insertion Sort), `cekUsernameSudahAda()` (Binary Search), `registrasiUser()` (`"ab"`), `loginUser()` (`"rb"` + `rewind()`), dan `loginAdmin()`. |
| **Anggota 3** | `user_akun.c` | `profilUser()` (pointer `->`), `ubahPasswordUser()` (`"rb+"` + `fseek`), `topUpSaldoUser()` (`"rb+"` + `fseek`), `kelolaAkunUser()` (`if / else if`), dan `menuUser()` (`switch`). |
| **Anggota 4** | `user_produk_keranjang.c` | Bubble Sort nama, Insertion Sort harga, Selection Sort stok, `cariProdukBinaryNama()` (Binary Search), serta keranjang `keranjang.dat` (`"ab"`, `"rb+"` + `fseek`, dan `remove()` + `rename()`). |
| **Anggota 5** | `user_transaksi.c` | `checkoutPembelian()` (Saldo Akun & Tunai, potong stok `"rb+"` + `fseek`, append `"ab"` ke `riwayat.dat`, `remove("keranjang.dat")`), `konversiMataUang()` (`18.390`, `%.2f`), dan `riwayatPembelianUser()`. |
| **Anggota 6** | `admin_produk.c` | `urutkanProdukIDAsc()` (Selection Sort), `tambahProdukAdmin()` (`"ab"`), `ubahProdukAdmin()` (Binary Search + `"rb+"`/`fseek`), `hapusProdukAdmin()` (`remove()` + `rename()`), `daftarProdukAdmin()`, `kelolaStokAdmin()`, dan `menuAdmin()`. |
| **Anggota 7** | `admin_user_laporan.c` | `tampilkanSemuaUserAdmin()` (`->`), `cariAkunUserAdmin()` (Sequential Search), `hapusAkunUserAdmin()` (`remove()` + `rename()`), `kelolaAkunUserAdmin()`, dan `laporanPenjualanAdmin()`. |

## Cara Compile & Menjalankan

- **Versi 1 file:**
  ```powershell
  gcc -Wall -Wextra DVends_program.c -o dvends.exe
  .\dvends.exe
  ```
- **Versi 7 file terpisah:**
  ```powershell
  gcc -Wall -Wextra main.c auth.c user_akun.c user_produk_keranjang.c user_transaksi.c admin_produk.c admin_user_laporan.c -o dvends.exe
  .\dvends.exe
  ```

## Akun Default Admin
- **Username**: `admin`
- **Password**: `admin123`
