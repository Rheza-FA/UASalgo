#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BARANG 100
#define JUMLAH_HARI 7

struct Barang {
    char kode[10];
    char nama[20];
    int harga;
    int stok;
};

int cariIndeksBarang(
    const struct Barang daftarBarang[],
    int jumlahBarang,
    const char *kode
) {
    int i;

    for (i = 0; i < jumlahBarang; i++) {
        if (strcmp(daftarBarang[i].kode, kode) == 0) {
            return i;
        }
    }

    return -1;
}

void tambahBarang(
    struct Barang daftarBarang[],
    int *jumlahBarang,
    int kapasitas,
    int penjualan[][JUMLAH_HARI]
) {
    int i;

    if (*jumlahBarang >= kapasitas) {
        printf("Daftar barang penuh!\n");
        return;
    }

    printf("Masukkan kode barang: ");
    scanf("%9s", daftarBarang[*jumlahBarang].kode);

    if (cariIndeksBarang(
            daftarBarang,
            *jumlahBarang,
            daftarBarang[*jumlahBarang].kode
        ) != -1) {
        printf("Kode sudah ada!\n");
        return;
    }

    printf("Masukkan nama barang: ");
    scanf("%19s", daftarBarang[*jumlahBarang].nama);

    printf("Masukkan harga barang: ");
    scanf("%d", &daftarBarang[*jumlahBarang].harga);

    printf("Masukkan stok barang: ");
    scanf("%d", &daftarBarang[*jumlahBarang].stok);

    for (i = 0; i < JUMLAH_HARI; i++) {
        penjualan[*jumlahBarang][i] = 0;
    }

    (*jumlahBarang)++;
    printf("Barang berhasil ditambahkan.\n");
}

void tampilkanSemuaBarang(
    const struct Barang daftarBarang[],
    int jumlahBarang
) {
    int i;

    if (jumlahBarang == 0) {
        printf("Belum ada barang.\n");
        return;
    }

    printf("\nData Barang:\n");
    for (i = 0; i < jumlahBarang; i++) {
        printf("Barang ke-%d:\n", i + 1);
        printf("Kode : %s\n", daftarBarang[i].kode);
        printf("Nama : %s\n", daftarBarang[i].nama);
        printf("Harga: %d\n", daftarBarang[i].harga);
        printf("Stok : %d\n", daftarBarang[i].stok);
    }
}

void cariBarang(
    const struct Barang daftarBarang[],
    int jumlahBarang
) {
    char kode[10];
    int indeksBarang;

    printf("Masukkan kode barang yang dicari: ");
    scanf("%9s", kode);

    indeksBarang = cariIndeksBarang(daftarBarang, jumlahBarang, kode);

    if (indeksBarang == -1) {
        printf("Barang tidak ditemukan.\n");
        return;
    }

    printf("Kode : %s\n", daftarBarang[indeksBarang].kode);
    printf("Nama : %s\n", daftarBarang[indeksBarang].nama);
    printf("Harga: %d\n", daftarBarang[indeksBarang].harga);
    printf("Stok : %d\n", daftarBarang[indeksBarang].stok);
}

void ubahBarang(struct Barang daftarBarang[], int jumlahBarang) {
    char kode[10];
    int indeksBarang;

    printf("Masukkan kode barang yang diubah: ");
    scanf("%9s", kode);

    indeksBarang = cariIndeksBarang(daftarBarang, jumlahBarang, kode);

    if (indeksBarang == -1) {
        printf("Barang tidak ditemukan.\n");
        return;
    }

    printf("Masukkan harga baru: ");
    scanf("%d", &daftarBarang[indeksBarang].harga);

    printf("Masukkan stok baru: ");
    scanf("%d", &daftarBarang[indeksBarang].stok);

    printf("Data berhasil diubah.\n");
}

int main(void) {
    int jumlahBarang = 0;
    int pilihan;
    int penjualan[MAX_BARANG][JUMLAH_HARI];
    struct Barang *daftarBarang =
        malloc(MAX_BARANG * sizeof(struct Barang));

    if (daftarBarang == NULL) {
        printf("Alokasi memori gagal.\n");
        return 1;
    }

    do {
        printf("\n=== MENU ===\n");
        printf("1. Tambah barang\n");
        printf("2. Tampilkan semua barang\n");
        printf("3. Cari barang\n");
        printf("4. Ubah barang\n");
        printf("0. Keluar\n");
        printf("Pilih: ");

        if (scanf("%d", &pilihan) != 1) {
            printf("Input tidak valid.\n");
            free(daftarBarang);
            return 1;
        }

        if (pilihan == 1) {
            tambahBarang(
                daftarBarang,
                &jumlahBarang,
                MAX_BARANG,
                penjualan
            );
        } else if (pilihan == 2) {
            tampilkanSemuaBarang(daftarBarang, jumlahBarang);
        } else if (pilihan == 3) {
            cariBarang(daftarBarang, jumlahBarang);
        } else if (pilihan == 4) {
            ubahBarang(daftarBarang, jumlahBarang);
        } else if (pilihan != 0) {
            printf("Pilihan tidak tersedia.\n");
        }
    } while (pilihan != 0);

    free(daftarBarang);
    return 0;
}
