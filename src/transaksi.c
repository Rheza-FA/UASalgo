#include <stdio.h>
#include "tipe_data.h"
#include "util.h"
#include "barang.h"
#include "transaksi.h"

/* ==================== MODUL B: TRANSAKSI PENJUALAN ==================== */

/*
 * Mengambil nomor ID transaksi berikutnya dari file riwayat_transaksi.txt.
 */
int ambilIdTransaksiBerikutnya(const char *namaFileRiwayat) {
    /*
     * TODO (Anggota 2 - Modul B):
     * 1. Buka namaFileRiwayat dengan mode "r" dan WAJIB cek if (fp == NULL).
     * 2. Jika file belum ada atau kosong, kembalikan 1.
     * 3. Baca setiap baris (idTransaksi;kodeBarang;jumlah;total;hari) untuk
     *    menemukan idTransaksi terbesar/terakhir, tutup file, lalu return idTerakhir + 1.
     */
    (void)namaFileRiwayat;

    return 1;
}

/*
 * Menulis satu baris catatan struct Transaksi ke file riwayat_transaksi.txt.
 */
int catatRiwayatTransaksi(const char *namaFileRiwayat, struct Transaksi trx) {
    /*
     * TODO (Anggota 2 - Modul B):
     * 1. Buka namaFileRiwayat dengan mode append ("a") dan WAJIB cek if (fp == NULL).
     * 2. Tulis satu baris dengan format: idTransaksi;kodeBarang;jumlah;total;hari
     * 3. Tutup file dengan fclose(fp) dan kembalikan 1 jika berhasil (0 jika gagal).
     */
    (void)namaFileRiwayat;
    (void)trx;

    return 0;
}

/*
 * Mencetak struk transaksi ke layar serta memproses uang bayar dan kembalian.
 */
void cetakStrukDanBayar(
    int idTransaksi,
    int hari,
    const struct Barang daftarBarang[],
    const int indeksDibeli[],
    const int jumlahDibeli[],
    int banyakItem,
    int totalBelanja
) {
    /*
     * TODO (Anggota 2 - Modul B):
     * 1. Tampilkan header struk (ID Transaksi dan Hari ke-n).
     * 2. Tampilkan daftar barang yang dibeli, jumlah unit, harga satuan, dan subtotal.
     * 3. Tampilkan total keseluruhan belanja.
     * 4. Minta input uang bayar menggunakan bacaIntegerAman() dengan batas minimal
     *    totalBelanja (uangBayar >= totalBelanja).
     * 5. Hitung kembalian (uangBayar - totalBelanja) dan tampilkan di bagian bawah struk.
     */
    (void)idTransaksi;
    (void)hari;
    (void)daftarBarang;
    (void)indeksDibeli;
    (void)jumlahDibeli;
    (void)banyakItem;
    (void)totalBelanja;

    printf("[TODO] Fitur Cetak Struk dan Pembayaran belum diimplementasikan.\n");
}

/*
 * Menjalankan proses utama transaksi penjualan kasir.
 */
void prosesTransaksiPenjualan(
    struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI]
) {
    /*
     * TODO (Anggota 2 - Modul B):
     * 1. Cek jika jumlahBarang == 0, tampilkan peringatan bahwa stok barang masih kosong.
     * 2. Minta input hari transaksi (1 sampai JUMLAH_HARI) memakai bacaIntegerAman().
     * 3. Ambil idTransaksi baru via ambilIdTransaksiBerikutnya(FILE_RIWAYAT).
     * 4. Lakukan perulangan input item belanja:
     *    - Cari barang dengan cariIndeksBarang().
     *    - Minta jumlah beli (> 0).
     *    - Cek ketersediaan stok: jika stok tidak mencukupi, tampilkan peringatan
     *      dan item tersebut tidak diproses.
     *    - Jika valid: kurangi daftarBarang[indeks].stok, tambahkan ke
     *      penjualan[indeks][hari - 1], isi struct Transaksi sementara, dan
     *      panggil catatRiwayatTransaksi(FILE_RIWAYAT, trx).
     *    - Tanyakan "Tambah barang lagi? (y/n): " memakai bacaKonfirmasi().
     * 5. Jika minimal ada 1 barang valid yang dibeli, panggil cetakStrukDanBayar().
     */
    (void)daftarBarang;
    (void)jumlahBarang;
    (void)penjualan;

    printf("[TODO] Fitur Transaksi Penjualan belum diimplementasikan.\n");
}
