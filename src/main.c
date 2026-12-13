#include <stdio.h>
#include "tipe_data.h"
#include "util.h"
#include "barang.h"
#include "transaksi.h"
#include "laporan.h"
#include "file_io.h"

/* Prototipe fungsi internal menu */
static void tampilkanMenuUtama(void);
static void tampilkanSubmenuBarang(void);
static void jalankanMenuBarang(
    struct Barang daftarBarang[],
    int *jumlahBarang,
    int penjualan[][JUMLAH_HARI]
);

/* ==================== MENU UTAMA & INTEGRASI MODUL ==================== */

/*
 * Menampilkan daftar pilihan Menu Utama sesuai format spesifikasi aplikasi.
 */
static void tampilkanMenuUtama(void) {
    printf("\n===== TOKO SEJAHTERA =====\n");
    printf("1. Kelola Barang (tambah, tampil, cari, ubah)\n");
    printf("2. Transaksi Penjualan\n");
    printf("3. Laporan Mingguan\n");
    printf("4. Simpan Data\n");
    printf("0. Keluar (simpan otomatis)\n");
}

/*
 * Menampilkan daftar pilihan pada Submenu Manajemen Barang (Modul A).
 */
static void tampilkanSubmenuBarang(void) {
    printf("\n--- KELOLA BARANG ---\n");
    printf("1. Tambah Barang\n");
    printf("2. Tampilkan Semua Barang\n");
    printf("3. Cari Barang\n");
    printf("4. Ubah Harga atau Stok\n");
    printf("0. Kembali ke Menu Utama\n");
}

/*
 * Menjalankan loop navigasi Submenu Manajemen Barang (Modul A).
 */
static void jalankanMenuBarang(
    struct Barang daftarBarang[],
    int *jumlahBarang,
    int penjualan[][JUMLAH_HARI]
) {
    int pilihan;
    int aktif = 1;

    while (aktif) {
        tampilkanSubmenuBarang();
        pilihan = bacaIntegerAman("Pilih menu barang (0-4): ", 0, 4);

        switch (pilihan) {
            case 1:
                tambahBarang(daftarBarang, jumlahBarang, penjualan);
                break;
            case 2:
                tampilkanSemuaBarang(daftarBarang, *jumlahBarang);
                break;
            case 3:
                cariBarang(daftarBarang, *jumlahBarang);
                break;
            case 4:
                ubahBarang(daftarBarang, *jumlahBarang);
                break;
            case 0:
                aktif = 0;
                break;
            default:
                break;
        }
    }
}

/*
 * Titik masuk utama program TOKO SEJAHTERA.
 * Seluruh struktur data utama dideklarasikan lokal di sini (tanpa variabel global)
 * dan dikirim ke setiap modul melalui parameter fungsi.
 */
int main(void) {
    struct Barang daftarBarang[MAX_BARANG];
    int penjualan[MAX_BARANG][JUMLAH_HARI];
    int jumlahBarang = 0;
    int pilihanMenu;
    int programBerjalan = 1;

    muatSemuaData(daftarBarang, &jumlahBarang, penjualan);

    while (programBerjalan) {
        tampilkanMenuUtama();
        pilihanMenu = bacaIntegerAman("Pilih menu (0-4): ", 0, 4);

        switch (pilihanMenu) {
            case 1:
                jalankanMenuBarang(daftarBarang, &jumlahBarang, penjualan);
                break;
            case 2:
                prosesTransaksiPenjualan(daftarBarang, jumlahBarang, penjualan);
                break;
            case 3:
                tampilkanLaporanMingguan(daftarBarang, jumlahBarang, penjualan);
                break;
            case 4:
                simpanSemuaData(daftarBarang, jumlahBarang, penjualan);
                break;
            case 0:
                simpanSemuaData(daftarBarang, jumlahBarang, penjualan);
                printf("Terima kasih telah menggunakan aplikasi TOKO SEJAHTERA.\n");
                programBerjalan = 0;
                break;
            default:
                break;
        }
    }

    return 0;
}
