#ifndef TIPE_DATA_H
#define TIPE_DATA_H

/* ==================== KONSTANTA & STRUKTUR DATA UTAMA ==================== */

/* Konstanta kapasitas dan aturan bisnis wajib sesuai spesifikasi */
#define MAX_BARANG 20
#define JUMLAH_HARI 7
#define BATAS_STOK_MENIPIS 5

/* Konstanta panjang string dan buffer pembacaan */
#define PANJANG_KODE 10
#define PANJANG_NAMA 40
#define UKURAN_BUFFER_INPUT 128
#define UKURAN_BARIS_FILE 256

/* Batas maksimum wajar untuk validasi input angka */
#define MAX_HARGA 100000000
#define MAX_STOK 100000
#define MAX_UANG_BAYAR 1000000000

/* Nama file penyimpanan data teks */
#define FILE_BARANG "barang.txt"
#define FILE_PENJUALAN "penjualan.txt"
#define FILE_RIWAYAT "riwayat_transaksi.txt"
#define FILE_LAPORAN "laporan_mingguan.txt"

/* Representasi satu data barang di inventori toko */
struct Barang {
    char kode[10];
    char nama[40];
    int harga;
    int stok;
};

/* Penampung sementara satu baris catatan transaksi untuk ditulis ke file riwayat */
struct Transaksi {
    int idTransaksi;
    char kodeBarang[10];
    int jumlah;
    int total;
    int hari; /* 1 sampai 7 */
};

#endif
