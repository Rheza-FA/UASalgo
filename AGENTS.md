# AGENTS.md — Proyek UAS Algoritma dan Pemrograman (TRPL Semester 1)

Dokumen ini adalah panduan wajib bagi AI Agent dalam merancang, menulis, meninjau, dan memelihara kode untuk **Aplikasi Inventori dan Kasir Toko Sederhana ("TOKO SEJAHTERA")**. Agent **wajib** mematuhi seluruh spesifikasi, batasan teknis, dan standar kualitas kode di bawah ini tanpa terkecuali.

---

## 1. Konteks Proyek
- **Nama Aplikasi**: Aplikasi Inventori dan Kasir Toko Sederhana (`TOKO SEJAHTERA`)
- **Mata Kuliah**: Algoritma dan Pemrograman (D4 Teknik Rekayasa Perangkat Lunak / TRPL, Semester 1)
- **Dosen Pengampu**: I Nyoman Saputra Wahyu Wijaya, S.Kom., M.Cs.
- **Tahun Akademik**: Ganjil 2026/2027
- **Bentuk & Waktu Pengerjaan**: Kelompok (4 mahasiswa per kelompok), durasi 2 minggu
- **Bahasa Pemrograman**: Bahasa C murni (standar C99/C11)
- **Antarmuka**: Konsol berbasis teks (CLI)
- **Penyimpanan**: File teks (`.txt`)
- **Tujuan Utama**: Menggabungkan konsep `struct`, matriks (array 2 dimensi), operasi file, dan fungsi modular dalam satu program utuh yang bersih, aman, dan mudah dipahami oleh mahasiswa Semester 1.

---

## 2. Aturan Keras & Larangan Mutlak (HARD CONSTRAINTS)

Agent **TIDAK BOLEH PERNAH** melanggar aturan berikut:

1. **Hanya Bahasa C Murni**:
   - DILARANG menggunakan C++ (`cin`, `cout`, `class`, `std::string`, `vector`, `namespace`, dll.) atau bahasa pemrograman lain (termasuk untuk skrip bantu).
   - Ekstensi file sumber wajib `.c` (dan `.h` jika menggunakan struktur modular). DILARANG menggunakan `.cpp`.
   - Program wajib dapat dikompilasi dengan compiler C (misalnya `gcc`) tanpa error.
2. **Batasan Library (Header)**:
   - **HANYA** diperbolehkan menggunakan 4 header standar berikut:
     - `#include <stdio.h>`
     - `#include <string.h>`
     - `#include <stdlib.h>`
     - `#include <ctype.h>`
   - **DILARANG** menggunakan header lain seperti `<stdbool.h>`, `<conio.h>`, `<windows.h>`, `<time.h>`, `<math.h>`, `<unistd.h>`, dll. Gunakan `int` (`1` untuk benar, `0` untuk salah) sebagai pengganti `bool`.
3. **Dilarang Menggunakan Variabel Global untuk Data Utama**:
   - Array `struct Barang`, matriks `penjualan`, dan variabel penghitung jumlah barang **TIDAK BOLEH** dideklarasikan sebagai variabel global.
   - Semua data utama wajib dideklarasikan di `main()` dan dikirim ke fungsi melalui parameter (pointer atau array).
   - Konstanta menggunakan `#define` (seperti `MAX_BARANG`) **diperbolehkan**.
4. **Wajib Cek `NULL` pada Setiap `fopen`**:
   - Setiap pemanggilan `fopen()` wajib diperiksa hasilnya (`if (fp == NULL)`). Program tidak boleh *crash* jika file belum ada saat pertama kali dijalankan.
5. **Validasi Input Angka Wajib Aman**:
   - Program **tidak boleh macet (*infinite loop*) atau *crash*** jika pengguna memasukkan huruf saat diminta angka.
   - Hindari `scanf("%d", ...)` secara mentah tanpa pembersihan buffer atau validasi. Gunakan pendekatan aman berbasis `fgets()` + konversi (`sscanf` atau `strtol`).
6. **Antarmuka Konsol & File Teks Saja**:
   - DILARANG membuat GUI, web, atau menggunakan database (SQLite, MySQL, dll.). Penyimpanan data hanya lewat file teks.
7. **Minimal 10 Fungsi**:
   - Program wajib dipecah menjadi **minimal 10 fungsi** yang terstruktur dengan baik (di luar `main()`). Boleh berada dalam satu file `.c`.

---

## 3. Prinsip Anti Over-Engineering

Agent harus menulis kode yang **sederhana, langsung pada sasaran, elegan, dan mudah dijelaskan** saat tanya jawab individu di depan dosen:

- **Gunakan Array Statis Sesuai Spesifikasi**: Gunakan `MAX_BARANG` (20) dengan array statis. **JANGAN** menggunakan alokasi memori dinamis (`malloc`, `realloc`, `free`) karena tidak diminta dan rawan *memory leak*.
- **Hindari Abstraksi Berlebihan**: Jangan membuat *function pointer*, *generic void pointer*, *macro* kompleks, atau *design pattern* rumit.
- **Hindari Kode *Platform-Specific***: Jangan gunakan `system("cls")` atau `system("clear")` jika tidak diperlukan, atau pastikan kode tetap portabel di Linux/Windows/macOS dengan `gcc`.
- **Fitur Bonus Hanya Jika Diminta**: Jangan langsung menambahkan fitur bonus (hapus barang, sorting top 3, diskon otomatis, login kasir, pemisahan multi-file) kecuali pengguna memintanya secara eksplisit. Fokus selesaikan Fitur Wajib (Modul A–D) dengan sempurna terlebih dahulu.

---

## 4. Rancangan Data & Format File (WAJIB SESUAI)

### A. Konstanta & Struktur Data
Gunakan definisi persis seperti berikut:

```c
#define MAX_BARANG 20
#define JUMLAH_HARI 7
#define BATAS_STOK_MENIPIS 5

struct Barang {
    char kode[10];
    char nama[40];
    int harga;
    int stok;
};

struct Transaksi {
    int idTransaksi;
    char kodeBarang[10];
    int jumlah;
    int total;
    int hari; /* 1 sampai 7 */
};
```

- **Catatan `struct Transaksi`**: Hanya digunakan sebagai penampung sementara untuk menulis satu baris catatan transaksi ke file `riwayat_transaksi.txt`. **JANGAN** menyimpannya ke dalam array di memori.
- **Matriks Penjualan**: `int penjualan[MAX_BARANG][JUMLAH_HARI];`
  - Baris (`0` sampai `jumlahBarang - 1`) berkorespondensi langsung dengan indeks pada array `struct Barang`.
  - Kolom (`0` sampai `6`) menyatakan Hari ke-1 sampai Hari ke-7.
  - Nilai sel adalah jumlah unit barang yang terjual. Matriks diperbarui otomatis setiap ada transaksi dan menjadi dasar laporan mingguan.

### B. Format File Penyimpanan
Gunakan titik koma (`;`) sebagai pemisah agar nama barang yang mengandung spasi tetap terbaca akurat. *(Format ini mengacu pada Lampiran A soal; format boleh disesuaikan hanya jika konsisten dan dijelaskan di laporan, namun sangat disarankan mengikuti format baku di bawah ini).*

1. **`barang.txt`**:
   - Baris 1: Jumlah barang (integer).
   - Baris berikutnya: `kode;nama;harga;stok`
   ```text
   3
   B001;Beras 5kg;65000;20
   B002;Minyak Goreng 1L;18000;35
   B003;Gula Pasir 1kg;16000;4
   ```

2. **`penjualan.txt`**:
   - Baris 1: Jumlah barang (integer).
   - Baris berikutnya: 7 angka dipisahkan spasi per barang (Hari 1 s.d. Hari 7).
   ```text
   3
   2 1 0 3 1 4 2
   5 3 2 6 4 8 5
   1 0 2 1 0 3 1
   ```

3. **`riwayat_transaksi.txt`**:
   - Mode penulisan: *append* (`"a"`).
   - Format satu baris per item terjual: `idTransaksi;kodeBarang;jumlah;total;hari`
   ```text
   1;B001;2;130000;1
   1;B003;1;16000;1
   2;B002;3;54000;1
   ```
   *(Catatan: Pastikan ID transaksi otomatis berlanjut/unik, misalnya dengan membaca ID terakhir dari file saat startup atau transaksi).*

4. **`laporan_mingguan.txt`**:
   - File hasil ekspor dari Modul C yang berisi tabel matriks penjualan, total per barang, total per hari, pendapatan per hari, pendapatan seminggu, barang terlaris, dan daftar peringatan stok menipis.

---

## 5. Spesifikasi Fitur Wajib

### Menu Utama
Tampilan menu utama wajib mengikuti struktur berikut:
```text
===== TOKO SEJAHTERA =====
1. Kelola Barang (tambah, tampil, cari, ubah)
2. Transaksi Penjualan
3. Laporan Mingguan
4. Simpan Data
0. Keluar (simpan otomatis)
```

### Modul A: Manajemen Barang
- **Tambah Barang**:
  - Cek apakah kapasitas `MAX_BARANG` sudah penuh.
  - Kode barang **tidak boleh duplikat** (lakukan pencarian terlebih dahulu).
  - Harga dan stok **tidak boleh negatif** (`>= 0`).
  - Inisialisasi baris matriks penjualan untuk barang baru dengan nilai `0` untuk semua 7 hari.
- **Tampilkan Semua Barang**:
  - Tampilkan dalam bentuk tabel rapi (`printf` dengan *width specifier* seperti `%-10s`, `%-30s`, `%10d`, `%6d`).
  - Jika belum ada barang, tampilkan pesan informatif.
- **Cari Barang**:
  - Cari berdasarkan kode barang. Tampilkan detail barang jika ditemukan, atau pesan tidak ditemukan.
- **Ubah Harga atau Stok**:
  - Cari barang berdasarkan kode.
  - Izinkan pengguna mengubah harga, stok, atau keduanya dengan validasi nilai tidak negatif (`>= 0`).

### Modul B: Transaksi Penjualan
- Pengguna memilih hari transaksi (`1` sampai `7`).
- Dalam satu transaksi, pengguna dapat memasukkan satu atau beberapa barang (looping dengan pertanyaan `"tambah barang lagi? (y/n)"`).
- Validasi kode barang (harus ada) dan jumlah beli (harus `> 0`).
- **Pemeriksaan Stok**: Jika stok tidak mencukupi, tampilkan pesan peringatan dan barang tersebut **tidak diproses**.
- Jika valid:
  - Stok barang berkurang otomatis.
  - Matriks `penjualan[indeks][hari - 1]` bertambah sesuai jumlah beli.
  - Catat setiap barang terjual ke `riwayat_transaksi.txt` menggunakan mode `"a"` (*append*) dengan `struct Transaksi`.
- **Cetak Struk**:
  - Tampilkan daftar barang yang dibeli dalam transaksi tersebut, jumlah, subtotal per item, total keseluruhan.
  - Minta input uang bayar (validasi uang bayar harus `>= total`).
  - Hitung dan tampilkan kembalian.

### Modul C: Laporan Mingguan
- Tampilkan matriks penjualan (`barang × hari`) dalam bentuk tabel rapi, lengkap dengan:
  - **Total per barang** (penjumlahan per baris).
  - **Total per hari** (penjumlahan per kolom).
- Hitung dan tampilkan **pendapatan per hari** dan **total pendapatan satu minggu**.
- Tampilkan **barang terlaris** (penjualan unit terbanyak dalam seminggu; tangani kondisi jika belum ada penjualan).
- Tampilkan **peringatan stok menipis** untuk barang dengan `stok < 5` (`BATAS_STOK_MENIPIS`).
- **Ekspor Laporan**: Simpan seluruh isi laporan tersebut ke file `laporan_mingguan.txt`.

### Modul D: Penyimpanan File
- **Muat Otomatis**: Saat program dibuka, otomatis muat `barang.txt` dan `penjualan.txt`. Jika file belum ada, buat/inisialisasi data kosong (`jumlahBarang = 0`, matriks bernilai `0`) dan program tetap berjalan tanpa error.
- **Simpan Manual & Otomatis**:
  - Menu `4. Simpan Data` menyimpan `barang.txt` dan `penjualan.txt`.
  - Menu `0. Keluar` otomatis menyimpan `barang.txt` dan `penjualan.txt` sebelum program berhenti.

---

## 6. Standar Kualitas Kode (Code Quality Guidelines)

Agent wajib mengoptimalkan kualitas kode pada aspek-aspek berikut:

### A. Struktur Direktori & Penamaan File
Jaga struktur proyek tetap bersih dan rapi:
- **Mode Standar (1 file `.c`)**:
  ```text
  project-toko-sejahtera/
  ├── main.c                  # Seluruh kode sumber aplikasi
  ├── barang.txt              # Data barang (minimal 8 barang untuk data contoh)
  ├── penjualan.txt           # Matriks penjualan
  ├── riwayat_transaksi.txt   # Riwayat transaksi (minimal 10 transaksi untuk data contoh)
  └── laporan_mingguan.txt    # Hasil ekspor laporan (dibuat saat ekspor)
  ```
- **Mode Modular (Hanya jika diminta untuk Bonus)**:
  ```text
  project-toko-sejahtera/
  ├── src/
  │   ├── main.c
  │   ├── barang.c
  │   ├── transaksi.c
  │   ├── laporan.c
  │   ├── file_io.c
  │   └── util.c
  ├── include/
  │   ├── tipe_data.h
  │   ├── barang.h
  │   ├── transaksi.h
  │   ├── laporan.h
  │   ├── file_io.h
  │   └── util.h
  └── data/ (atau di root agar mudah dijalankan)
  ```
- Gunakan `snake_case` huruf kecil untuk semua nama file dan folder (tanpa spasi).

### B. Penamaan (Naming Conventions)
- **Konstanta (`#define`)**: `UPPER_SNAKE_CASE` (contoh: `MAX_BARANG`, `JUMLAH_HARI`, `FILE_BARANG`).
- **Struct**: `PascalCase` sesuai soal (`struct Barang`, `struct Transaksi`).
- **Variabel & Parameter**: `camelCase` deskriptif dalam Bahasa Indonesia yang konsisten (contoh: `jumlahBarang`, `indeksBarang`, `totalPendapatan`, `uangBayar`). Hindari nama 1 huruf kecuali untuk iterator loop (`i`, `j`).
- **Fungsi**: `camelCase` dimulai dengan kata kerja yang jelas sesuai modulnya (contoh: `tambahBarang()`, `cariIndeksBarang()`, `prosesTransaksi()`, `tampilkanLaporanMingguan()`, `muatDataBarang()`, `bacaIntegerAman()`).

### C. Modularitas & Desain Fungsi
- **Single Responsibility**: Setiap fungsi hanya melakukan satu tugas spesifik.
- **Ukuran Fungsi**: Usahakan setiap fungsi ringkas (idealnya 15–50 baris). Jika terlalu panjang, pecah menjadi fungsi pembantu (*helper function*).
- **Prototipe Fungsi**: Deklarasikan seluruh prototipe fungsi di bagian atas file (sebelum `main()`) yang dikelompokkan berdasarkan modul (Utilitas, Modul A, Modul B, Modul C, Modul D).

### D. Komentar yang Efektif
- Gunakan gaya komentar standar C (`/* ... */` atau `//`).
- Berikan header komentar singkat di atas setiap fungsi yang menjelaskan: **tujuan fungsi**, **parameter penting**, dan **nilai kembali (return)**.
- Berikan komentar pemisah antar modul (contoh: `/* ==================== MODUL A: MANAJEMEN BARANG ==================== */`).
- **Jangan** menulis komentar yang menjelaskan hal yang sudah jelas (contoh buruk: `i++; // tambah i dengan 1`). Jelaskan *alasan* logika jika ada bagian yang tidak langsung terlihat.

### E. Kerapian, Efisiensi, & Validasi Input
- **Indentasi**: Konsisten menggunakan **4 spasi** (tanpa tab campuran).
- **Braces**: Gaya K&R (kurung kurawal buka `{` di baris yang sama dengan `if`, `for`, `while`, fungsi).
- **Tanpa *Magic Numbers***: Gunakan `#define` untuk angka batas (`20`, `7`, `5`, panjang buffer string).
- **Fungsi Input Aman**: Buat fungsi utilitas khusus, misalnya:
  - `bacaStringAman(char *buffer, int ukuran)` menggunakan `fgets()` dan menghapus karakter `\n` di akhir.
  - `bacaIntegerAman(const char *pesan, int min, int max)` yang mengulang permintaan input sampai pengguna memasukkan bilangan bulat valid dalam rentang yang ditentukan.
- **Efisiensi**: Hindari membaca ulang file berulang kali di dalam loop. Lakukan operasi pada array/matriks di memori, lalu simpan ke file saat dibutuhkan.

---

## 7. Kompilasi & Verifikasi Wajib

Sebelum menyatakan kode selesai, Agent wajib memastikan:
1. Kode dikompilasi bersih tanpa error maupun warning menggunakan:
   ```bash
   gcc -Wall -Wextra -std=c99 main.c -o toko_sejahtera
   ```
2. **Checklist Pengujian Skenario Kritis (Minimal 8 Skenario untuk Tabel Pengujian Laporan)**:
   - [ ] Menjalankan program saat file `.txt` belum ada (tidak error, data kosong).
   - [ ] Memasukkan huruf/simbol saat diminta input menu, harga, stok, atau hari (tidak *infinite loop*).
   - [ ] Menambah barang dengan kode duplikat (ditolak).
   - [ ] Menambah/mengubah barang dengan harga atau stok negatif (ditolak).
   - [ ] Transaksi dengan jumlah melebihi stok (ditolak, stok tidak berubah).
   - [ ] Transaksi dengan uang bayar kurang dari total (diminta input ulang).
   - [ ] Transaksi multi-barang dalam satu struk (stok & matriks terupdate akurat, semua item tercatat di `riwayat_transaksi.txt` dengan `idTransaksi` yang sama).
   - [ ] Ekspor laporan menghasilkan `laporan_mingguan.txt` yang rapi dan akurat.
   - [ ] Data tetap utuh setelah keluar (`0`) dan program dibuka kembali.
   - [ ] Data contoh tersedia dengan minimal **8 barang** di `barang.txt` dan **10 transaksi** di `riwayat_transaksi.txt` (sinkron dengan `penjualan.txt`).

---

## 8. Luaran Proyek, Pembagian Peran, Penilaian & Bonus

Agent wajib memahami konteks luaran dan kolaborasi berikut saat membantu dokumentasi, data contoh, atau pembagian kode:

- **Luaran yang Dikumpulkan**:
  1. Kode sumber (`.c`) beserta file data contoh berisi **minimal 8 barang** dan **10 transaksi**.
  2. Laporan singkat (**PDF, 4 sampai 6 halaman**) berisi: deskripsi aplikasi, rancangan `struct` dan matriks, flowchart menu utama, daftar fungsi beserta fungsinya, tabel pengujian (**minimal 8 skenario**), tangkapan layar tiap fitur, serta pembagian tugas dan kendala.
  3. Presentasi dan demo langsung di depan dosen, dilanjutkan tanya jawab individu.
- **Pembagian Peran yang Disarankan (4 Anggota)**:
  - **Anggota 1**: Modul A (manajemen barang) dan validasi input.
  - **Anggota 2**: Modul B (transaksi dan struk).
  - **Anggota 3**: Modul C (laporan, penjumlahan baris & kolom matriks, barang terlaris).
  - **Anggota 4**: Modul D (file), menu utama, integrasi, dan pengujian.
  - *Catatan*: Setiap anggota wajib membuat catatan kontribusi harian singkat (**logbook**) dan memahami seluruh program karena nilai individu = `nilai kelompok × faktor kontribusi` (dari logbook, penilaian antaranggota, dan tanya jawab individu).
- **Bobot Rubrik Penilaian**:
  - Kelengkapan & kebenaran fitur (Modul A–D): `35%`
  - Penggunaan `struct`, matriks, & operasi file: `20%`
  - Demo & tanya jawab individu: `15%`
  - Kualitas kode (fungsi, komentar, kerapian, penamaan): `10%`
  - Validasi input & penanganan kesalahan: `10%`
  - Pengujian: `5%` | Laporan: `5%`
- **Opsi Pengembangan / Bonus (Maksimal +10%, Hanya Dikerjakan Jika Diminta Pengguna)**:
  1. Fitur hapus barang.
  2. Pengurutan barang berdasarkan total penjualan (tiga barang terlaris).
  3. Diskon otomatis untuk pembelian di atas jumlah tertentu.
  4. Login kasir dengan username dan password yang disimpan di file.
  5. Pemisahan program ke beberapa file (`.c` dan `.h`).