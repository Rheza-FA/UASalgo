#ifndef FILE_IO_H
#define FILE_IO_H

#include "tipe_data.h"

/* ==================== MODUL D: PENYIMPANAN & PEMBACAAN FILE ==================== */

/*
 * Mengisi seluruh elemen matriks penjualan [MAX_BARANG][JUMLAH_HARI] dengan nilai 0.
 * Parameter:
 *   - penjualan : matriks penjualan yang akan diinisialisasi
 */
void inisialisasiMatriksPenjualan(int penjualan[][JUMLAH_HARI]);

/*
 * Memuat data barang dari file teks (format: kode;nama;harga;stok).
 * Aman apabila file belum ada (jumlahBarang diatur ke 0 tanpa error).
 * Parameter:
 *   - namaFile     : nama file sumber (barang.txt)
 *   - daftarBarang : array struct Barang tujuan pemuatan data
 *   - jumlahBarang : pointer ke variabel penyimpan banyaknya barang yang dimuat
 * Return: 1 jika file ditemukan dan berhasil dibaca, 0 jika file belum ada.
 */
int muatDataBarang(
    const char *namaFile,
    struct Barang daftarBarang[],
    int *jumlahBarang
);

/*
 * Memuat matriks penjualan dari file teks (7 kolom hari per baris barang).
 * Seluruh matriks selalu diinisialisasi ke 0 terlebih dahulu agar aman jika file belum ada.
 * Parameter:
 *   - namaFile     : nama file sumber (penjualan.txt)
 *   - penjualan    : matriks penjualan tujuan pemuatan data
 *   - jumlahBarang : jumlah barang yang aktif di memori
 * Return: 1 jika file ditemukan dan dibaca, 0 jika file belum ada.
 */
int muatDataPenjualan(
    const char *namaFile,
    int penjualan[][JUMLAH_HARI],
    int jumlahBarang
);

/*
 * Menyimpan seluruh daftar barang dari memori ke file teks barang.txt.
 * Parameter:
 *   - namaFile     : nama file tujuan (barang.txt)
 *   - daftarBarang : array struct Barang yang akan disimpan
 *   - jumlahBarang : banyaknya barang saat ini
 * Return: 1 jika berhasil disimpan, 0 jika gagal membuka file.
 */
int simpanDataBarang(
    const char *namaFile,
    const struct Barang daftarBarang[],
    int jumlahBarang
);

/*
 * Menyimpan matriks penjualan dari memori ke file teks penjualan.txt.
 * Parameter:
 *   - namaFile     : nama file tujuan (penjualan.txt)
 *   - penjualan    : matriks penjualan [MAX_BARANG][JUMLAH_HARI]
 *   - jumlahBarang : banyaknya baris barang aktif yang akan disimpan
 * Return: 1 jika berhasil disimpan, 0 jika gagal membuka file.
 */
int simpanDataPenjualan(
    const char *namaFile,
    int penjualan[][JUMLAH_HARI],
    int jumlahBarang
);

/*
 * Memuat data barang.txt dan penjualan.txt sekaligus saat aplikasi dimulai.
 * Parameter:
 *   - daftarBarang : array struct Barang
 *   - jumlahBarang : pointer penghitung jumlah barang
 *   - penjualan    : matriks penjualan [MAX_BARANG][JUMLAH_HARI]
 */
void muatSemuaData(
    struct Barang daftarBarang[],
    int *jumlahBarang,
    int penjualan[][JUMLAH_HARI]
);

/*
 * Menyimpan data barang.txt dan penjualan.txt sekaligus dan menampilkan statusnya.
 * Parameter:
 *   - daftarBarang : array struct Barang
 *   - jumlahBarang : banyaknya barang saat ini
 *   - penjualan    : matriks penjualan [MAX_BARANG][JUMLAH_HARI]
 * Return: 1 jika kedua file berhasil disimpan, 0 jika terjadi kegagalan.
 */
int simpanSemuaData(
    const struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI]
);

#endif
