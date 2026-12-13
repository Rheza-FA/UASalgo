#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "tipe_data.h"
#include "util.h"
#include "barang.h"

/* Prototipe fungsi bantu internal */
static void pangkasSpasi(char *teks);
static void bacaTeksWajib(const char *pesan, char *buffer, int ukuran);

/* ==================== MODUL A: MANAJEMEN BARANG ==================== */

/*
 * Memangkas spasi di bagian awal dan akhir string secara in-place.
 */
static void pangkasSpasi(char *teks) {
    int awal = 0;
    int akhir;
    int panjang;

    if (teks == NULL) {
        return;
    }

    while (isspace((unsigned char)teks[awal])) {
        awal++;
    }

    if (awal > 0) {
        memmove(teks, teks + awal, strlen(teks + awal) + 1);
    }

    panjang = (int)strlen(teks);
    akhir = panjang - 1;
    while (akhir >= 0 && isspace((unsigned char)teks[akhir])) {
        teks[akhir] = '\0';
        akhir--;
    }
}

/*
 * Meminta input string yang tidak boleh kosong dan tidak boleh mengandung
 * karakter titik koma (';') agar format file barang.txt tetap terjaga.
 */
static void bacaTeksWajib(const char *pesan, char *buffer, int ukuran) {
    while (1) {
        if (pesan != NULL) {
            printf("%s", pesan);
        }

        bacaStringAman(buffer, ukuran);
        pangkasSpasi(buffer);

        if (buffer[0] == '\0') {
            if (feof(stdin)) {
                return;
            }
            printf("[PERINGATAN] Input tidak boleh kosong.\n");
        } else if (strchr(buffer, ';') != NULL) {
            printf("[PERINGATAN] Input tidak boleh mengandung karakter titik koma (';').\n");
        } else {
            return;
        }
    }
}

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
 * Menambahkan satu barang baru ke daftarBarang dengan validasi kapasitas,
 * keunikan kode, serta harga dan stok tidak negatif, lalu mereset matriksnya ke 0.
 */
void tambahBarang(
    struct Barang daftarBarang[],
    int *jumlahBarang,
    int penjualan[][JUMLAH_HARI]
) {
    struct Barang itemBaru;
    int hari;

    if (*jumlahBarang >= MAX_BARANG) {
        printf("[PERINGATAN] Kapasitas inventori penuh (maksimal %d barang).\n", MAX_BARANG);
        return;
    }

    printf("\n--- TAMBAH BARANG BARU ---\n");
    bacaTeksWajib("Masukkan kode barang: ", itemBaru.kode, PANJANG_KODE);
    if (itemBaru.kode[0] == '\0') {
        return;
    }

    if (cariIndeksBarang(daftarBarang, *jumlahBarang, itemBaru.kode) != -1) {
        printf("[PERINGATAN] Kode barang '%s' sudah digunakan! Gunakan kode lain.\n",
               itemBaru.kode);
        return;
    }

    bacaTeksWajib("Masukkan nama barang: ", itemBaru.nama, PANJANG_NAMA);
    if (itemBaru.nama[0] == '\0') {
        return;
    }

    itemBaru.harga = bacaIntegerAman("Masukkan harga barang (Rp): ", 0, MAX_HARGA);
    itemBaru.stok = bacaIntegerAman("Masukkan stok awal: ", 0, MAX_STOK);

    daftarBarang[*jumlahBarang] = itemBaru;
    for (hari = 0; hari < JUMLAH_HARI; hari++) {
        penjualan[*jumlahBarang][hari] = 0;
    }
    (*jumlahBarang)++;

    printf("[INFO] Barang '%s' (%s) berhasil ditambahkan.\n",
           itemBaru.nama, itemBaru.kode);
}

/*
 * Menampilkan seluruh barang dalam bentuk tabel yang rapi.
 */
void tampilkanSemuaBarang(const struct Barang daftarBarang[], int jumlahBarang) {
    int i;

    if (jumlahBarang <= 0) {
        printf("[INFO] Belum ada data barang di inventori.\n");
        return;
    }

    printf("\n--------------------------------------------------------------------\n");
    printf("%-4s %-10s %-30s %12s %6s\n",
           "No", "Kode", "Nama Barang", "Harga (Rp)", "Stok");
    printf("--------------------------------------------------------------------\n");

    for (i = 0; i < jumlahBarang; i++) {
        printf("%-4d %-10s %-30.30s %12d %6d\n",
               i + 1,
               daftarBarang[i].kode,
               daftarBarang[i].nama,
               daftarBarang[i].harga,
               daftarBarang[i].stok);
    }

    printf("--------------------------------------------------------------------\n");
}

/*
 * Mencari barang berdasarkan kode dan menampilkan rincian lengkapnya.
 */
void cariBarang(const struct Barang daftarBarang[], int jumlahBarang) {
    char kodeCari[PANJANG_KODE];
    int indeks;

    if (jumlahBarang <= 0) {
        printf("[INFO] Belum ada data barang di inventori.\n");
        return;
    }

    bacaTeksWajib("Masukkan kode barang yang dicari: ", kodeCari, PANJANG_KODE);
    if (kodeCari[0] == '\0') {
        return;
    }

    indeks = cariIndeksBarang(daftarBarang, jumlahBarang, kodeCari);
    if (indeks == -1) {
        printf("[INFO] Barang dengan kode '%s' tidak ditemukan.\n", kodeCari);
        return;
    }

    printf("\nDetail Barang Ditemukan:\n");
    printf("  Kode  : %s\n", daftarBarang[indeks].kode);
    printf("  Nama  : %s\n", daftarBarang[indeks].nama);
    printf("  Harga : Rp %d\n", daftarBarang[indeks].harga);
    printf("  Stok  : %d\n", daftarBarang[indeks].stok);
}

/*
 * Mengubah harga, stok, atau keduanya untuk barang yang dipilih berdasarkan kode.
 */
void ubahBarang(struct Barang daftarBarang[], int jumlahBarang) {
    char kodeCari[PANJANG_KODE];
    int indeks;
    int opsi;

    if (jumlahBarang <= 0) {
        printf("[INFO] Belum ada data barang di inventori.\n");
        return;
    }

    bacaTeksWajib("Masukkan kode barang yang akan diubah: ", kodeCari, PANJANG_KODE);
    if (kodeCari[0] == '\0') {
        return;
    }

    indeks = cariIndeksBarang(daftarBarang, jumlahBarang, kodeCari);
    if (indeks == -1) {
        printf("[PERINGATAN] Barang dengan kode '%s' tidak ditemukan.\n", kodeCari);
        return;
    }

    printf("\nData Saat Ini -> %s (%s) | Harga: Rp %d | Stok: %d\n",
           daftarBarang[indeks].nama,
           daftarBarang[indeks].kode,
           daftarBarang[indeks].harga,
           daftarBarang[indeks].stok);
    printf("1. Ubah Harga\n");
    printf("2. Ubah Stok\n");
    printf("3. Ubah Harga dan Stok\n");
    printf("0. Batal\n");

    opsi = bacaIntegerAman("Pilih perubahan (0-3): ", 0, 3);
    if (opsi == 0) {
        printf("[INFO] Perubahan data dibatalkan.\n");
        return;
    }

    if (opsi == 1 || opsi == 3) {
        daftarBarang[indeks].harga = bacaIntegerAman("Masukkan harga baru (Rp): ", 0, MAX_HARGA);
    }
    if (opsi == 2 || opsi == 3) {
        daftarBarang[indeks].stok = bacaIntegerAman("Masukkan stok baru: ", 0, MAX_STOK);
    }

    printf("[INFO] Data barang '%s' berhasil diperbarui.\n", daftarBarang[indeks].nama);
}
