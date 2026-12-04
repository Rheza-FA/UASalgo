#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "tipe_data.h"

/* ==================== MODUL B: TRANSAKSI PENJUALAN ==================== */

/*
 * Menentukan nomor ID transaksi berikutnya dengan membaca ID terakhir
 * pada file riwayat transaksi (jika file sudah ada).
 * Parameter:
 *   - namaFileRiwayat : path/nama file riwayat_transaksi.txt
 * Return: ID transaksi baru yang unik (>= 1).
 */
int ambilIdTransaksiBerikutnya(const char *namaFileRiwayat);

/*
 * Mencatat satu item barang yang terjual ke file riwayat_transaksi.txt
 * menggunakan mode append ("a").
 * Parameter:
 *   - namaFileRiwayat : path/nama file riwayat_transaksi.txt
 *   - trx             : data satu baris transaksi (struct Transaksi)
 * Return: 1 jika berhasil ditulis, 0 jika gagal membuka/menulis file.
 */
int catatRiwayatTransaksi(const char *namaFileRiwayat, struct Transaksi trx);

/*
 * Menampilkan struk belanja lengkap ke layar, meminta input uang pembayaran
 * dari pelanggan (uangBayar >= totalBelanja), dan menampilkan kembalian.
 * Parameter:
 *   - idTransaksi  : nomor ID transaksi saat ini
 *   - hari         : hari transaksi (1 sampai 7)
 *   - daftarBarang : array struct Barang untuk membaca nama & harga satuan
 *   - indeksDibeli : array indeks barang yang dibeli pada transaksi ini
 *   - jumlahDibeli : array jumlah unit per item yang dibeli
 *   - banyakItem   : jumlah baris item pada struk
 *   - totalBelanja : total harga keseluruhan yang harus dibayar
 */
void cetakStrukDanBayar(
    int idTransaksi,
    int hari,
    const struct Barang daftarBarang[],
    const int indeksDibeli[],
    const int jumlahDibeli[],
    int banyakItem,
    int totalBelanja
);

/*
 * Menjalankan alur utama transaksi penjualan kasir (pilih hari, input multi-barang,
 * cek stok, kurangi stok, perbarui matriks penjualan, catat riwayat, cetak struk).
 * Parameter:
 *   - daftarBarang : array struct Barang (stok berkurang saat terjual)
 *   - jumlahBarang : banyaknya barang di inventori saat ini
 *   - penjualan    : matriks penjualan [MAX_BARANG][JUMLAH_HARI] (bertambah saat terjual)
 */
void prosesTransaksiPenjualan(
    struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI]
);

#endif
