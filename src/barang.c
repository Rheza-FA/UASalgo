#include <stdio.h>
#include <string.h>
#include "tipe_data.h"
#include "util.h"
#include "barang.h"

/* ==================== MODUL A: MANAJEMEN BARANG ==================== */

/*
 * Mencari indeks barang berdasarkan pencocokan kode barang secara eksak.
 * Return: indeks (0 s.d. jumlahBarang - 1) jika ditemukan, atau -1 jika tidak ditemukan.
 */
int cariIndeksBarang(const struct Barang daftarBarang[], int jumlahBarang, const char *kode) {
    int i;

    if (daftarBarang == NULL || kode == NULL) {
        return -1;
    }

    for (i = 0; i < jumlahBarang; i++) {
        if (strcmp(daftarBarang[i].kode, kode) == 0) {
            return i;
        }
    }

    return -1;
}

/*
 * Menambahkan barang baru ke dalam array daftarBarang.
 */
void tambahBarang(
    struct Barang daftarBarang[],
    int *jumlahBarang,
    int penjualan[][JUMLAH_HARI]
) {
    /*
     * TODO (Anggota 1 - Modul A):
     * 1. Cek apakah *jumlahBarang sudah mencapai MAX_BARANG.
     * 2. Minta input kode barang dengan bacaStringAman() (pastikan tidak kosong & tanpa ';').
     * 3. Cek duplikasi kode menggunakan cariIndeksBarang(); tolak jika sudah ada.
     * 4. Minta input nama barang (pastikan tidak kosong & tanpa ';').
     * 5. Minta input harga dan stok menggunakan bacaIntegerAman() dengan batas >= 0.
     * 6. Simpan ke daftarBarang[*jumlahBarang], set penjualan[*jumlahBarang][0..6] = 0,
     *    lalu tambah (*jumlahBarang)++.
     */
    (void)daftarBarang;
    (void)jumlahBarang;
    (void)penjualan;

    printf("[TODO] Fitur Tambah Barang belum diimplementasikan.\n");
}

/*
 * Menampilkan seluruh barang dalam bentuk tabel rapi.
 */
void tampilkanSemuaBarang(const struct Barang daftarBarang[], int jumlahBarang) {
    /*
     * TODO (Anggota 1 - Modul A):
     * 1. Jika jumlahBarang == 0, tampilkan pesan informatif bahwa belum ada data barang.
     * 2. Tampilkan header dan isi tabel menggunakan width specifier printf
     *    (contoh: %-10s untuk kode, %-30s untuk nama, %10d untuk harga, %6d untuk stok).
     */
    (void)daftarBarang;
    (void)jumlahBarang;

    printf("[TODO] Fitur Tampilkan Semua Barang belum diimplementasikan.\n");
}

/*
 * Mencari barang berdasarkan input kode dan menampilkan detailnya.
 */
void cariBarang(const struct Barang daftarBarang[], int jumlahBarang) {
    /*
     * TODO (Anggota 1 - Modul A):
     * 1. Jika jumlahBarang == 0, tampilkan pesan belum ada barang.
     * 2. Minta input kode barang dengan bacaStringAman(kode, PANJANG_KODE).
     * 3. Panggil cariIndeksBarang(daftarBarang, jumlahBarang, kode).
     * 4. Tampilkan detail barang jika indeks >= 0, atau pesan barang tidak ditemukan.
     */
    (void)daftarBarang;
    (void)jumlahBarang;

    printf("[TODO] Fitur Cari Barang belum diimplementasikan.\n");
}

/*
 * Mengubah harga atau stok barang berdasarkan kode barang.
 */
void ubahBarang(struct Barang daftarBarang[], int jumlahBarang) {
    /*
     * TODO (Anggota 1 - Modul A):
     * 1. Cari barang berdasarkan kode menggunakan cariIndeksBarang().
     * 2. Jika ditemukan, beri opsi mengubah harga, stok, atau keduanya.
     * 3. Validasi nilai harga baru dan stok baru tidak boleh negatif (>= 0)
     *    menggunakan bacaIntegerAman().
     */
    (void)daftarBarang;
    (void)jumlahBarang;

    printf("[TODO] Fitur Ubah Harga atau Stok Barang belum diimplementasikan.\n");
}
