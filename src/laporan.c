#include <stdio.h>
#include "tipe_data.h"
#include "laporan.h"

/* ==================== MODUL C: LAPORAN MINGGUAN ==================== */

/*
 * Menghitung total unit terjual dalam seminggu untuk satu barang (penjumlahan baris).
 */
int hitungTotalPerBarang(int penjualan[][JUMLAH_HARI], int indeksBarang) {
    /*
     * TODO (Anggota 3 - Modul C):
     * Jumlahkan elemen penjualan[indeksBarang][0] sampai penjualan[indeksBarang][JUMLAH_HARI - 1].
     */
    (void)penjualan;
    (void)indeksBarang;

    return 0;
}

/*
 * Menghitung total unit terjual dari seluruh barang pada satu hari (penjumlahan kolom).
 */
int hitungTotalUnitPerHari(
    int penjualan[][JUMLAH_HARI],
    int jumlahBarang,
    int indeksHari
) {
    /*
     * TODO (Anggota 3 - Modul C):
     * Jumlahkan elemen penjualan[0][indeksHari] sampai penjualan[jumlahBarang - 1][indeksHari].
     */
    (void)penjualan;
    (void)jumlahBarang;
    (void)indeksHari;

    return 0;
}

/*
 * Menghitung total pendapatan rupiah pada hari tertentu.
 */
int hitungPendapatanPerHari(
    const struct Barang daftarBarang[],
    int penjualan[][JUMLAH_HARI],
    int jumlahBarang,
    int indeksHari
) {
    /*
     * TODO (Anggota 3 - Modul C):
     * Hitung akumulasi (penjualan[i][indeksHari] * daftarBarang[i].harga)
     * untuk seluruh barang i = 0 s.d. jumlahBarang - 1.
     */
    (void)daftarBarang;
    (void)penjualan;
    (void)jumlahBarang;
    (void)indeksHari;

    return 0;
}

/*
 * Mencari indeks barang dengan total penjualan unit terbanyak dalam seminggu.
 */
int cariIndeksBarangTerlaris(int penjualan[][JUMLAH_HARI], int jumlahBarang) {
    /*
     * TODO (Anggota 3 - Modul C):
     * 1. Gunakan hitungTotalPerBarang() untuk membandingkan total penjualan tiap barang.
     * 2. Kembalikan indeks barang dengan unit terjual tertinggi.
     * 3. Jika jumlahBarang == 0 atau seluruh penjualan masih 0, kembalikan -1.
     */
    (void)penjualan;
    (void)jumlahBarang;

    return -1;
}

/*
 * Mengekspor seluruh isi laporan mingguan ke file laporan_mingguan.txt.
 */
int eksporLaporanMingguan(
    const char *namaFile,
    const struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI]
) {
    /*
     * TODO (Anggota 3 - Modul C):
     * 1. Buka namaFile dengan mode "w" dan WAJIB cek if (fp == NULL).
     * 2. Tulis tabel matriks penjualan, total per barang, total per hari,
     *    pendapatan per hari & seminggu, barang terlaris, serta daftar
     *    peringatan stok menipis (stok < BATAS_STOK_MENIPIS).
     * 3. Tutup file dengan fclose(fp) dan kembalikan 1 jika berhasil (0 jika gagal).
     */
    (void)namaFile;
    (void)daftarBarang;
    (void)jumlahBarang;
    (void)penjualan;

    return 0;
}

/*
 * Menampilkan laporan penjualan mingguan ke layar dan mengekspornya ke file.
 */
void tampilkanLaporanMingguan(
    const struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI]
) {
    /*
     * TODO (Anggota 3 - Modul C):
     * 1. Tampilkan tabel matriks penjualan (barang x 7 hari) beserta total baris & kolom.
     * 2. Tampilkan pendapatan per hari dan total pendapatan satu minggu.
     * 3. Tampilkan barang terlaris menggunakan cariIndeksBarangTerlaris().
     * 4. Tampilkan peringatan stok menipis untuk barang dengan stok < BATAS_STOK_MENIPIS (5).
     * 5. Panggil eksporLaporanMingguan(FILE_LAPORAN, daftarBarang, jumlahBarang, penjualan).
     */
    (void)daftarBarang;
    (void)jumlahBarang;
    (void)penjualan;

    printf("[TODO] Fitur Laporan Mingguan belum diimplementasikan.\n");
}
