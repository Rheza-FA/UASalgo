#ifndef LAPORAN_H
#define LAPORAN_H

#include "tipe_data.h"

/* ==================== MODUL C: LAPORAN MINGGUAN ==================== */

/*
 * Menghitung total unit terjual selama 7 hari untuk satu barang tertentu (jumlah baris).
 * Parameter:
 *   - penjualan    : matriks penjualan [MAX_BARANG][JUMLAH_HARI]
 *   - indeksBarang : indeks baris barang (0 s.d. jumlahBarang - 1)
 * Return: total unit terjual untuk barang tersebut dalam seminggu.
 */
int hitungTotalPerBarang(int penjualan[][JUMLAH_HARI], int indeksBarang);

/*
 * Menghitung total seluruh unit barang yang terjual pada hari tertentu (jumlah kolom).
 * Parameter:
 *   - penjualan    : matriks penjualan [MAX_BARANG][JUMLAH_HARI]
 *   - jumlahBarang : banyaknya barang saat ini
 *   - indeksHari   : indeks kolom hari (0 untuk Hari ke-1 s.d. 6 untuk Hari ke-7)
 * Return: total unit terjual pada hari tersebut.
 */
int hitungTotalUnitPerHari(
    int penjualan[][JUMLAH_HARI],
    int jumlahBarang,
    int indeksHari
);

/*
 * Menghitung total pendapatan (rupiah) dari seluruh barang pada hari tertentu.
 * Parameter:
 *   - daftarBarang : array struct Barang untuk melihat harga tiap barang
 *   - penjualan    : matriks penjualan [MAX_BARANG][JUMLAH_HARI]
 *   - jumlahBarang : banyaknya barang saat ini
 *   - indeksHari   : indeks kolom hari (0 s.d. 6)
 * Return: nominal pendapatan pada hari tersebut.
 */
int hitungPendapatanPerHari(
    const struct Barang daftarBarang[],
    int penjualan[][JUMLAH_HARI],
    int jumlahBarang,
    int indeksHari
);

/*
 * Mencari indeks barang dengan total unit penjualan tertinggi selama seminggu.
 * Parameter:
 *   - penjualan    : matriks penjualan [MAX_BARANG][JUMLAH_HARI]
 *   - jumlahBarang : banyaknya barang saat ini
 * Return: indeks barang terlaris, atau -1 jika belum ada barang/penjualan sama sekali.
 */
int cariIndeksBarangTerlaris(int penjualan[][JUMLAH_HARI], int jumlahBarang);

/*
 * Mengekspor seluruh laporan penjualan mingguan ke file teks laporan_mingguan.txt.
 * Parameter:
 *   - namaFile     : path/nama file tujuan ekspor (laporan_mingguan.txt)
 *   - daftarBarang : array struct Barang
 *   - jumlahBarang : banyaknya barang saat ini
 *   - penjualan    : matriks penjualan [MAX_BARANG][JUMLAH_HARI]
 * Return: 1 jika ekspor berhasil, 0 jika gagal membuka/menulis file.
 */
int eksporLaporanMingguan(
    const char *namaFile,
    const struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI]
);

/*
 * Menampilkan laporan penjualan mingguan lengkap ke layar (matriks penjualan,
 * total baris & kolom, pendapatan harian & mingguan, barang terlaris, stok menipis)
 * serta mengekspor hasilnya ke laporan_mingguan.txt.
 * Parameter:
 *   - daftarBarang : array struct Barang
 *   - jumlahBarang : banyaknya barang saat ini
 *   - penjualan    : matriks penjualan [MAX_BARANG][JUMLAH_HARI]
 */
void tampilkanLaporanMingguan(
    const struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI]
);

#endif
