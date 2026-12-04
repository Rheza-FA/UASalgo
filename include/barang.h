#ifndef BARANG_H
#define BARANG_H

#include "tipe_data.h"

/* ==================== MODUL A: MANAJEMEN BARANG ==================== */

/*
 * Mencari posisi indeks barang di dalam daftar berdasarkan kode barang.
 * Parameter:
 *   - daftarBarang : array struct Barang yang sedang aktif di memori
 *   - jumlahBarang : banyaknya barang yang tersimpan saat ini
 *   - kode         : string kode barang yang dicari
 * Return: indeks barang (0 s.d. jumlahBarang - 1) jika ditemukan, atau -1 jika tidak ada.
 */
int cariIndeksBarang(const struct Barang daftarBarang[], int jumlahBarang, const char *kode);

/*
 * Menambahkan satu barang baru ke daftar inventori dan menginisialisasi
 * baris matriks penjualannya menjadi 0 untuk ke-7 hari.
 * Parameter:
 *   - daftarBarang : array struct Barang untuk ditambah elemennya
 *   - jumlahBarang : pointer ke penghitung jumlah barang (bertambah 1 jika sukses)
 *   - penjualan    : matriks penjualan [MAX_BARANG][JUMLAH_HARI]
 */
void tambahBarang(struct Barang daftarBarang[], int *jumlahBarang, int penjualan[][JUMLAH_HARI]);

/*
 * Menampilkan seluruh daftar barang dalam format tabel yang rapi.
 * Parameter:
 *   - daftarBarang : array struct Barang yang akan ditampilkan
 *   - jumlahBarang : banyaknya barang saat ini
 */
void tampilkanSemuaBarang(const struct Barang daftarBarang[], int jumlahBarang);

/*
 * Meminta input kode barang dari pengguna dan menampilkan detail barang tersebut.
 * Parameter:
 *   - daftarBarang : array struct Barang
 *   - jumlahBarang : banyaknya barang saat ini
 */
void cariBarang(const struct Barang daftarBarang[], int jumlahBarang);

/*
 * Mengubah harga dan/atau stok barang yang dipilih berdasarkan kodenya.
 * Parameter:
 *   - daftarBarang : array struct Barang yang akan diperbarui datanya
 *   - jumlahBarang : banyaknya barang saat ini
 */
void ubahBarang(struct Barang daftarBarang[], int jumlahBarang);

#endif
