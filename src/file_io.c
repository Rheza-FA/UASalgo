#include <stdio.h>
#include <string.h>
#include "tipe_data.h"
#include "file_io.h"

/* Prototipe fungsi bantu internal */
static void hapusNewlineAkhir(char *teks);

/* ==================== MODUL D: PENYIMPANAN & PEMBACAAN FILE ==================== */

/*
 * Menghapus karakter '\n' dan '\r' di bagian akhir baris hasil pembacaan file.
 */
static void hapusNewlineAkhir(char *teks) {
    int panjang;

    if (teks == NULL) {
        return;
    }

    panjang = (int)strlen(teks);
    while (panjang > 0 && (teks[panjang - 1] == '\n' || teks[panjang - 1] == '\r')) {
        teks[panjang - 1] = '\0';
        panjang--;
    }
}

/*
 * Mengisi seluruh sel matriks penjualan [MAX_BARANG][JUMLAH_HARI] dengan 0.
 */
void inisialisasiMatriksPenjualan(int penjualan[][JUMLAH_HARI]) {
    int i;
    int j;

    for (i = 0; i < MAX_BARANG; i++) {
        for (j = 0; j < JUMLAH_HARI; j++) {
            penjualan[i][j] = 0;
        }
    }
}

/*
 * Memuat daftar barang dari file teks dengan format:
 * Baris 1 : jumlah barang
 * Baris n : kode;nama;harga;stok
 */
int muatDataBarang(
    const char *namaFile,
    struct Barang daftarBarang[],
    int *jumlahBarang
) {
    FILE *fp;
    char baris[UKURAN_BARIS_FILE];
    int targetJumlah = 0;
    int jumlahTerbaca = 0;
    struct Barang itemSementara;

    *jumlahBarang = 0;

    fp = fopen(namaFile, "r");
    if (fp == NULL) {
        printf("[INFO] File '%s' belum ada. Memulai dengan data barang kosong.\n", namaFile);
        return 0;
    }

    if (fgets(baris, UKURAN_BARIS_FILE, fp) == NULL) {
        fclose(fp);
        return 1;
    }

    if (sscanf(baris, "%d", &targetJumlah) != 1 || targetJumlah <= 0) {
        fclose(fp);
        return 1;
    }

    if (targetJumlah > MAX_BARANG) {
        targetJumlah = MAX_BARANG;
    }

    while (jumlahTerbaca < targetJumlah && fgets(baris, UKURAN_BARIS_FILE, fp) != NULL) {
        hapusNewlineAkhir(baris);
        if (baris[0] == '\0') {
            continue;
        }

        if (sscanf(baris, "%9[^;];%39[^;];%d;%d",
                   itemSementara.kode,
                   itemSementara.nama,
                   &itemSementara.harga,
                   &itemSementara.stok) == 4) {
            if (itemSementara.harga >= 0 && itemSementara.stok >= 0) {
                daftarBarang[jumlahTerbaca] = itemSementara;
                jumlahTerbaca++;
            }
        }
    }

    *jumlahBarang = jumlahTerbaca;
    fclose(fp);
    return 1;
}

/*
 * Memuat matriks penjualan dari file teks dengan format:
 * Baris 1 : jumlah barang
 * Baris n : 7 angka dipisahkan spasi (Hari ke-1 sampai Hari ke-7)
 */
int muatDataPenjualan(
    const char *namaFile,
    int penjualan[][JUMLAH_HARI],
    int jumlahBarang
) {
    FILE *fp;
    int jumlahBarisFile = 0;
    int batasBaris;
    int nilaiUnit;
    int i;
    int j;

    inisialisasiMatriksPenjualan(penjualan);

    fp = fopen(namaFile, "r");
    if (fp == NULL) {
        printf("[INFO] File '%s' belum ada. Matriks penjualan disiapkan kosong (0).\n", namaFile);
        return 0;
    }

    if (fscanf(fp, "%d", &jumlahBarisFile) != 1 || jumlahBarisFile <= 0) {
        fclose(fp);
        return 1;
    }

    batasBaris = jumlahBarisFile;
    if (batasBaris > jumlahBarang) {
        batasBaris = jumlahBarang;
    }
    if (batasBaris > MAX_BARANG) {
        batasBaris = MAX_BARANG;
    }

    for (i = 0; i < batasBaris; i++) {
        for (j = 0; j < JUMLAH_HARI; j++) {
            if (fscanf(fp, "%d", &nilaiUnit) == 1 && nilaiUnit >= 0) {
                penjualan[i][j] = nilaiUnit;
            }
        }
    }

    fclose(fp);
    return 1;
}

/*
 * Menyimpan seluruh data barang dari array struct ke file barang.txt.
 */
int simpanDataBarang(
    const char *namaFile,
    const struct Barang daftarBarang[],
    int jumlahBarang
) {
    FILE *fp;
    int i;

    fp = fopen(namaFile, "w");
    if (fp == NULL) {
        printf("[ERROR] Gagal membuka file '%s' untuk menyimpan data barang.\n", namaFile);
        return 0;
    }

    fprintf(fp, "%d\n", jumlahBarang);
    for (i = 0; i < jumlahBarang; i++) {
        fprintf(fp, "%s;%s;%d;%d\n",
                daftarBarang[i].kode,
                daftarBarang[i].nama,
                daftarBarang[i].harga,
                daftarBarang[i].stok);
    }

    fclose(fp);
    return 1;
}

/*
 * Menyimpan matriks penjualan 7 hari ke file penjualan.txt.
 */
int simpanDataPenjualan(
    const char *namaFile,
    int penjualan[][JUMLAH_HARI],
    int jumlahBarang
) {
    FILE *fp;
    int i;
    int j;

    fp = fopen(namaFile, "w");
    if (fp == NULL) {
        printf("[ERROR] Gagal membuka file '%s' untuk menyimpan matriks penjualan.\n", namaFile);
        return 0;
    }

    fprintf(fp, "%d\n", jumlahBarang);
    for (i = 0; i < jumlahBarang; i++) {
        for (j = 0; j < JUMLAH_HARI; j++) {
            fprintf(fp, "%d%s", penjualan[i][j], (j < JUMLAH_HARI - 1) ? " " : "\n");
        }
    }

    fclose(fp);
    return 1;
}

/*
 * Memuat data barang dan matriks penjualan secara berurutan saat startup.
 */
void muatSemuaData(
    struct Barang daftarBarang[],
    int *jumlahBarang,
    int penjualan[][JUMLAH_HARI]
) {
    int statusBarang;
    int statusPenjualan;

    statusBarang = muatDataBarang(FILE_BARANG, daftarBarang, jumlahBarang);
    statusPenjualan = muatDataPenjualan(FILE_PENJUALAN, penjualan, *jumlahBarang);

    if (statusBarang && statusPenjualan) {
        printf("[INFO] Berhasil memuat %d barang beserta data penjualan.\n", *jumlahBarang);
    }
}

/*
 * Menyimpan data barang dan matriks penjualan sekaligus ke masing-masing file.
 */
int simpanSemuaData(
    const struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI]
) {
    int suksesBarang;
    int suksesPenjualan;

    suksesBarang = simpanDataBarang(FILE_BARANG, daftarBarang, jumlahBarang);
    suksesPenjualan = simpanDataPenjualan(FILE_PENJUALAN, penjualan, jumlahBarang);

    if (suksesBarang && suksesPenjualan) {
        printf("[INFO] Data barang dan matriks penjualan berhasil disimpan.\n");
        return 1;
    }

    printf("[PERINGATAN] Sebagian atau seluruh data gagal disimpan.\n");
    return 0;
}
