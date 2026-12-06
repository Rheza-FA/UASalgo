#ifndef TRANSAKSI_H
#define TRANSAKSI_H

// Asumsi struct untuk barang (sesuaikan dengan modul Anda)
typedef struct {
    int id;
    char nama[50];
    int stok;
    float harga;
} Barang;

// Deklarasi fungsi yang harus diisi
int ambilIdTransaksiBerikutnya();
void catatRiwayatTransaksi(int idTransaksi, Barang barang, int jumlah, float subtotal);
void cetakStrukDanBayar(Barang barang[], int indeksBarang[], int jumlahBeli[], int totalItem);
void prosesTransaksiPenjualan();

#endif