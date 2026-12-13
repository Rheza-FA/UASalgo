#include <stdio.h>
#include <string.h>
#include "tipe_data.h"
#include "util.h"
#include "barang.h"
#include "transaksi.h"

/* Kapasitas maksimum baris belanja dalam satu struk transaksi berjalan */
#define MAX_ITEM_STRUK 100

/* Prototipe fungsi bantu internal */
static int prosesInputSatuItem(
    int idTransaksi,
    int hari,
    struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI],
    int *indeksTerpilih,
    int *jumlahTerbeli
);

/* ==================== MODUL B: TRANSAKSI PENJUALAN ==================== */

/*
 * Mengambil nomor ID transaksi berikutnya dari file riwayat_transaksi.txt.
 * Jika file belum ada atau kosong, penomoran dimulai dari 1.
 */
int ambilIdTransaksiBerikutnya(const char *namaFileRiwayat) {
    FILE *fp;
    char baris[UKURAN_BARIS_FILE];
    int idTerakhir = 0;
    int idBaris = 0;

    if (namaFileRiwayat == NULL) {
        return 1;
    }

    fp = fopen(namaFileRiwayat, "r");
    if (fp == NULL) {
        return 1;
    }

    while (fgets(baris, UKURAN_BARIS_FILE, fp) != NULL) {
        if (sscanf(baris, "%d;", &idBaris) == 1 && idBaris > idTerakhir) {
            idTerakhir = idBaris;
        }
    }

    fclose(fp);
    return idTerakhir + 1;
}

/*
 * Menulis satu baris catatan struct Transaksi ke file riwayat_transaksi.txt
 * menggunakan mode append ("a") dengan format: idTransaksi;kodeBarang;jumlah;total;hari
 */
int catatRiwayatTransaksi(const char *namaFileRiwayat, struct Transaksi trx) {
    FILE *fp;

    if (namaFileRiwayat == NULL) {
        return 0;
    }

    fp = fopen(namaFileRiwayat, "a");
    if (fp == NULL) {
        printf("[ERROR] Gagal membuka file '%s' untuk mencatat riwayat transaksi.\n",
               namaFileRiwayat);
        return 0;
    }

    fprintf(fp, "%d;%s;%d;%d;%d\n",
            trx.idTransaksi,
            trx.kodeBarang,
            trx.jumlah,
            trx.total,
            trx.hari);

    fclose(fp);
    return 1;
}

/*
 * Mencetak struk transaksi rapi ke layar serta memvalidasi uang bayar dan kembalian.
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
    int i;
    int indeks;
    int jumlah;
    int subtotal;
    int batasMaksBayar;
    int uangBayar;
    int kembalian;

    printf("\n====================================================================\n");
    printf("                     STRUK BELANJA TOKO SEJAHTERA                   \n");
    printf("ID Transaksi : %-20d            Hari ke-%d\n", idTransaksi, hari);
    printf("--------------------------------------------------------------------\n");
    printf("%-8s %-26s %10s %6s %12s\n",
           "Kode", "Nama Barang", "Harga", "Jml", "Subtotal");
    printf("--------------------------------------------------------------------\n");

    for (i = 0; i < banyakItem; i++) {
        indeks = indeksDibeli[i];
        jumlah = jumlahDibeli[i];
        subtotal = daftarBarang[indeks].harga * jumlah;
        printf("%-8s %-26.26s %10d %6d %12d\n",
               daftarBarang[indeks].kode,
               daftarBarang[indeks].nama,
               daftarBarang[indeks].harga,
               jumlah,
               subtotal);
    }

    printf("--------------------------------------------------------------------\n");
    printf("%-52s Rp %10d\n", "TOTAL BELANJA", totalBelanja);
    printf("====================================================================\n");

    batasMaksBayar = (totalBelanja > MAX_UANG_BAYAR) ? totalBelanja : MAX_UANG_BAYAR;
    do {
        uangBayar = bacaIntegerAman("Masukkan uang bayar (Rp): ", 0, batasMaksBayar);
        if (uangBayar < totalBelanja) {
            printf("[PERINGATAN] Uang bayar kurang! Minimal pembayaran Rp %d.\n",
                   totalBelanja);
        }
    } while (uangBayar < totalBelanja && !feof(stdin));

    kembalian = (uangBayar >= totalBelanja) ? (uangBayar - totalBelanja) : 0;
    printf("--------------------------------------------------------------------\n");
    printf("%-52s Rp %10d\n", "Uang Bayar", uangBayar);
    printf("%-52s Rp %10d\n", "Kembalian", kembalian);
    printf("====================================================================\n");
}

/*
 * Memproses input satu item barang pada transaksi aktif:
 * memvalidasi kode & stok, memperbarui stok & matriks, serta menulis riwayat.
 * Return: 1 jika barang valid dan berhasil diproses, 0 jika ditolak.
 */
static int prosesInputSatuItem(
    int idTransaksi,
    int hari,
    struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI],
    int *indeksTerpilih,
    int *jumlahTerbeli
) {
    char kodeInput[PANJANG_KODE];
    int indeks;
    int jumlahBeli;
    int subtotal;
    struct Transaksi trx;

    printf("Masukkan kode barang: ");
    bacaStringAman(kodeInput, PANJANG_KODE);

    indeks = cariIndeksBarang(daftarBarang, jumlahBarang, kodeInput);
    if (indeks == -1) {
        printf("[PERINGATAN] Barang dengan kode '%s' tidak ditemukan.\n", kodeInput);
        return 0;
    }

    jumlahBeli = bacaIntegerAman("Masukkan jumlah beli: ", 1, MAX_STOK);
    if (jumlahBeli > daftarBarang[indeks].stok) {
        printf("[PERINGATAN] Stok '%s' tidak mencukupi (sisa stok: %d). Barang tidak diproses.\n",
               daftarBarang[indeks].nama,
               daftarBarang[indeks].stok);
        return 0;
    }

    subtotal = daftarBarang[indeks].harga * jumlahBeli;
    daftarBarang[indeks].stok -= jumlahBeli;
    penjualan[indeks][hari - 1] += jumlahBeli;

    trx.idTransaksi = idTransaksi;
    strcpy(trx.kodeBarang, daftarBarang[indeks].kode);
    trx.jumlah = jumlahBeli;
    trx.total = subtotal;
    trx.hari = hari;
    catatRiwayatTransaksi(FILE_RIWAYAT, trx);

    *indeksTerpilih = indeks;
    *jumlahTerbeli = jumlahBeli;
    printf("[INFO] %s x%d (Subtotal Rp %d) berhasil ditambahkan.\n",
           daftarBarang[indeks].nama,
           jumlahBeli,
           subtotal);
    return 1;
}

/*
 * Menjalankan alur utama transaksi penjualan kasir.
 */
void prosesTransaksiPenjualan(
    struct Barang daftarBarang[],
    int jumlahBarang,
    int penjualan[][JUMLAH_HARI]
) {
    int hari;
    int idTransaksi;
    int indeksDibeli[MAX_ITEM_STRUK];
    int jumlahDibeli[MAX_ITEM_STRUK];
    int banyakItem = 0;
    int totalBelanja = 0;
    int lanjutTambah = 1;
    int indeksItem = 0;
    int jumlahItem = 0;

    if (jumlahBarang <= 0) {
        printf("[PERINGATAN] Belum ada barang di inventori. Tambahkan barang terlebih dahulu.\n");
        return;
    }

    printf("\n--- TRANSAKSI PENJUALAN ---\n");
    tampilkanSemuaBarang(daftarBarang, jumlahBarang);

    hari = bacaIntegerAman("Masukkan hari transaksi (1-7): ", 1, JUMLAH_HARI);
    idTransaksi = ambilIdTransaksiBerikutnya(FILE_RIWAYAT);

    while (lanjutTambah && banyakItem < MAX_ITEM_STRUK) {
        if (prosesInputSatuItem(idTransaksi, hari, daftarBarang, jumlahBarang,
                                penjualan, &indeksItem, &jumlahItem)) {
            indeksDibeli[banyakItem] = indeksItem;
            jumlahDibeli[banyakItem] = jumlahItem;
            totalBelanja += daftarBarang[indeksItem].harga * jumlahItem;
            banyakItem++;
        }

        if (banyakItem < MAX_ITEM_STRUK) {
            lanjutTambah = bacaKonfirmasi("Tambah barang lagi? (y/n): ");
        }
    }

    if (banyakItem > 0) {
        cetakStrukDanBayar(idTransaksi, hari, daftarBarang,
                           indeksDibeli, jumlahDibeli, banyakItem, totalBelanja);
    } else {
        printf("[INFO] Tidak ada barang yang diproses pada transaksi ini.\n");
    }
}
