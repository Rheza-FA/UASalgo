#include <stdio.h>
#include "tipe_data.h"
#include "laporan.h"

/* Prototipe fungsi bantu internal */
static void tulisMatriks(FILE *keluaran, const struct Barang daftarBarang[],
                         int jumlahBarang, int penjualan[][JUMLAH_HARI]);
static void tulisRingkasan(FILE *keluaran, const struct Barang daftarBarang[],
                           int jumlahBarang, int penjualan[][JUMLAH_HARI]);
static void tulisStokMenipis(FILE *keluaran, const struct Barang daftarBarang[],
                             int jumlahBarang);
static void tulisLaporan(FILE *keluaran, const struct Barang daftarBarang[],
                         int jumlahBarang, int penjualan[][JUMLAH_HARI]);

/* ==================== MODUL C: LAPORAN MINGGUAN ==================== */

/*
 * Menghitung total unit terjual dalam seminggu untuk satu barang (penjumlahan baris).
 */
int hitungTotalPerBarang(int penjualan[][JUMLAH_HARI], int indeksBarang) {
    int hari;
    int total = 0;

    for (hari = 0; hari < JUMLAH_HARI; hari++) {
        total += penjualan[indeksBarang][hari];
    }

    return total;
}

/*
 * Menghitung total unit terjual dari seluruh barang pada satu hari (penjumlahan kolom).
 */
int hitungTotalUnitPerHari(
    int penjualan[][JUMLAH_HARI],
    int jumlahBarang,
    int indeksHari
) {
    int i;
    int total = 0;

    for (i = 0; i < jumlahBarang; i++) {
        total += penjualan[i][indeksHari];
    }

    return total;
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
    int i;
    int pendapatan = 0;

    for (i = 0; i < jumlahBarang; i++) {
        pendapatan += penjualan[i][indeksHari] * daftarBarang[i].harga;
    }

    return pendapatan;
}

/*
 * Mencari indeks barang dengan total penjualan unit terbanyak dalam seminggu.
 * Jika ada yang seri, barang pertama yang dipilih. Return -1 jika belum ada penjualan.
 */
int cariIndeksBarangTerlaris(int penjualan[][JUMLAH_HARI], int jumlahBarang) {
    int i;
    int total;
    int terbanyak = 0;
    int indeksTerlaris = -1;

    for (i = 0; i < jumlahBarang; i++) {
        total = hitungTotalPerBarang(penjualan, i);
        if (total > terbanyak) {
            terbanyak = total;
            indeksTerlaris = i;
        }
    }

    return indeksTerlaris;
}

/*
 * Menulis tabel matriks penjualan beserta total per barang dan per hari.
 */
static void tulisMatriks(FILE *keluaran, const struct Barang daftarBarang[],
                         int jumlahBarang, int penjualan[][JUMLAH_HARI]) {
    int i;
    int hari;

    fprintf(keluaran, "%-8s %-20s", "Kode", "Nama");
    for (hari = 0; hari < JUMLAH_HARI; hari++) {
        fprintf(keluaran, "    H%d", hari + 1);
    }
    fprintf(keluaran, "  Total\n");

    for (i = 0; i < jumlahBarang; i++) {
        fprintf(keluaran, "%-8s %-20.20s", daftarBarang[i].kode, daftarBarang[i].nama);
        for (hari = 0; hari < JUMLAH_HARI; hari++) {
            fprintf(keluaran, " %5d", penjualan[i][hari]);
        }
        fprintf(keluaran, " %6d\n", hitungTotalPerBarang(penjualan, i));
    }

    fprintf(keluaran, "%-29s", "Total per hari");
    for (hari = 0; hari < JUMLAH_HARI; hari++) {
        fprintf(keluaran, " %5d", hitungTotalUnitPerHari(penjualan, jumlahBarang, hari));
    }
    fprintf(keluaran, "\n");
}

/*
 * Menulis pendapatan harian, pendapatan seminggu, dan barang terlaris.
 */
static void tulisRingkasan(FILE *keluaran, const struct Barang daftarBarang[],
                           int jumlahBarang, int penjualan[][JUMLAH_HARI]) {
    int hari;
    int pendapatan;
    int totalPendapatan = 0;
    int indeksTerlaris;

    fprintf(keluaran, "\nPendapatan:\n");
    for (hari = 0; hari < JUMLAH_HARI; hari++) {
        pendapatan = hitungPendapatanPerHari(daftarBarang, penjualan, jumlahBarang, hari);
        totalPendapatan += pendapatan;
        fprintf(keluaran, "  Hari %d   : Rp %d\n", hari + 1, pendapatan);
    }
    fprintf(keluaran, "  Seminggu : Rp %d\n", totalPendapatan);

    indeksTerlaris = cariIndeksBarangTerlaris(penjualan, jumlahBarang);
    if (indeksTerlaris == -1) {
        fprintf(keluaran, "\nBarang terlaris: belum ada penjualan\n");
    } else {
        fprintf(keluaran, "\nBarang terlaris: %s (%d unit)\n",
                daftarBarang[indeksTerlaris].nama,
                hitungTotalPerBarang(penjualan, indeksTerlaris));
    }
}

/*
 * Menulis daftar barang yang stoknya di bawah BATAS_STOK_MENIPIS.
 */
static void tulisStokMenipis(FILE *keluaran, const struct Barang daftarBarang[],
                             int jumlahBarang) {
    int i;
    int adaMenipis = 0;

    fprintf(keluaran, "\nPeringatan stok menipis (stok < %d):\n", BATAS_STOK_MENIPIS);
    for (i = 0; i < jumlahBarang; i++) {
        if (daftarBarang[i].stok < BATAS_STOK_MENIPIS) {
            fprintf(keluaran, "  - %s %s (sisa %d)\n", daftarBarang[i].kode,
                    daftarBarang[i].nama, daftarBarang[i].stok);
            adaMenipis = 1;
        }
    }

    if (!adaMenipis) {
        fprintf(keluaran, "  Semua stok aman.\n");
    }
}

/*
 * Menulis isi laporan lengkap ke layar (stdout) atau ke file.
 */
static void tulisLaporan(FILE *keluaran, const struct Barang daftarBarang[],
                         int jumlahBarang, int penjualan[][JUMLAH_HARI]) {
    fprintf(keluaran, "\n===== LAPORAN MINGGUAN TOKO SEJAHTERA =====\n");

    if (jumlahBarang == 0) {
        fprintf(keluaran, "Belum ada data barang.\n");
        return;
    }

    tulisMatriks(keluaran, daftarBarang, jumlahBarang, penjualan);
    tulisRingkasan(keluaran, daftarBarang, jumlahBarang, penjualan);
    tulisStokMenipis(keluaran, daftarBarang, jumlahBarang);
}

/*
 * Mengekspor seluruh isi laporan mingguan ke file teks.
 * Return: 1 jika berhasil, 0 jika gagal membuka/menulis file.
 */
int eksporLaporanMingguan(
    const char *namaFile,
    const struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI]
) {
    int gagalTulis;
    FILE *fp = fopen(namaFile, "w");

    if (fp == NULL) {
        return 0;
    }

    tulisLaporan(fp, daftarBarang, jumlahBarang, penjualan);
    gagalTulis = ferror(fp);

    if (fclose(fp) != 0 || gagalTulis) {
        return 0;
    }

    return 1;
}

/*
 * Menampilkan laporan penjualan mingguan ke layar dan mengekspornya ke file.
 */
void tampilkanLaporanMingguan(
    const struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI]
) {
    tulisLaporan(stdout, daftarBarang, jumlahBarang, penjualan);

    if (eksporLaporanMingguan(FILE_LAPORAN, daftarBarang, jumlahBarang, penjualan)) {
        printf("\nLaporan disimpan ke %s\n", FILE_LAPORAN);
    } else {
        printf("\n[PERINGATAN] Gagal menyimpan laporan ke %s\n", FILE_LAPORAN);
    }
}
