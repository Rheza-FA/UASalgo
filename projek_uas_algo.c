#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BARANG 100
#define MAX_HARI 30

// ==========================================
// 1. DEFINISI STRUCT & VARIABEL GLOBAL
// ==========================================
typedef struct {
    int id;
    char nama[50];
    int stok;
    float harga;
} Barang;

// Variabel Global (Didefinisikan di sini agar bisa diakses fungsi lain)
Barang daftarBarang[MAX_BARANG];
int jumlahBarang = 0; 
int penjualan[MAX_BARANG][MAX_HARI] = {0}; // Matriks penjualan

// ==========================================
// 2. FUNGSI-FUNGSI MODUL TRANSAKSI (Tugas Anda)
// ==========================================

int ambilIdTransaksiBerikutnya() {
    FILE *file = fopen("riwayat_transaksi.txt", "r");
    int idTerakhir = 0;
    int idSekarang;
    char buffer[256];

    if (file == NULL) {
        return 1; // Jika file belum ada, mulai dari ID 1
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        if (sscanf(buffer, "%d", &idSekarang) == 1) {
            idTerakhir = idSekarang;
        }
    }
    fclose(file);
    return idTerakhir + 1;
}

void catatRiwayatTransaksi(int idTransaksi, Barang barang, int jumlah, float subtotal) {
    FILE *file = fopen("riwayat_transaksi.txt", "a");
    if (file == NULL) {
        printf("Gagal membuka file riwayat_transaksi.txt\n");
        return;
    }
    // Format: ID|Nama Barang|Jumlah|Subtotal
    fprintf(file, "%d|%s|%d|%.2f\n", idTransaksi, barang.nama, jumlah, subtotal);
    fclose(file);
}

void cetakStrukDanBayar(Barang barang[], int indeksBarang[], int jumlahBeli[], int totalItem) {
    float totalBelanja = 0;
    float uangBayar = 0;

    printf("\n====================================\n");
    printf("           STRUK BELANJA            \n");
    printf("====================================\n");
    printf("%-15s %-5s %-10s %-10s\n", "Barang", "Qty", "Harga", "Subtotal");

    for (int i = 0; i < totalItem; i++) {
        int idx = indeksBarang[i];
        int qty = jumlahBeli[i];
        float subtotal = barang[idx].harga * qty;
        
        printf("%-15s %-5d %-10.0f %-10.0f\n", 
               barang[idx].nama, qty, barang[idx].harga, subtotal);
        
        totalBelanja += subtotal;
    }

    printf("------------------------------------\n");
    printf("TOTAL      : Rp %.2f\n", totalBelanja);
    printf("------------------------------------\n");

    do {
        printf("Uang Bayar : Rp ");
        scanf("%f", &uangBayar);
        if (uangBayar < totalBelanja) {
            printf("Uang tidak cukup! Kurang Rp %.2f\n", totalBelanja - uangBayar);
        }
    } while (uangBayar < totalBelanja);

    printf("Kembalian  : Rp %.2f\n", uangBayar - totalBelanja);
    printf("====================================\n");
}

void prosesTransaksiPenjualan() {
    int pilihan;
    int selesai = 0;
    
    int indeksBarang[100];
    int jumlahBeli[100];
    int totalItem = 0;
    
    int idTransaksi = ambilIdTransaksiBerikutnya();
    
    printf("\n=== TRANSAKSI PENJUALAN BARU (ID: %d) ===\n", idTransaksi);

    while (!selesai) {
        printf("\nDaftar Barang Tersedia:\n");
        if (jumlahBarang == 0) {
            printf("(Belum ada barang. Silakan tambah barang di menu utama)\n");
            return;
        }
        
        for(int i=0; i<jumlahBarang; i++) {
            printf("%d. %s (Stok: %d) - Rp %.2f\n", i+1, daftarBarang[i].nama, daftarBarang[i].stok, daftarBarang[i].harga);
        }
        
        printf("Pilih nomor barang (1-%d) atau 0 untuk batal: ", jumlahBarang);
        scanf("%d", &pilihan);

        if (pilihan == 0) return; // Batal transaksi

        if (pilihan < 1 || pilihan > jumlahBarang) {
            printf("Pilihan tidak valid!\n");
            continue;
        }
        
        int idx = pilihan - 1; 
        
        int qty;
        printf("Masukkan jumlah beli: ");
        scanf("%d", &qty);

        if (qty > daftarBarang[idx].stok) {
            printf("Stok tidak mencukupi! Sisa stok: %d\n", daftarBarang[idx].stok);
        } else if (qty <= 0) {
             printf("Jumlah tidak valid!\n");
        } else {
            daftarBarang[idx].stok -= qty;
            
            indeksBarang[totalItem] = idx;
            jumlahBeli[totalItem] = qty;
            totalItem++;
            
            int hariIni = 1; 
            penjualan[idx][hariIni - 1] += qty;

            float subtotal = daftarBarang[idx].harga * qty;
            catatRiwayatTransaksi(idTransaksi, daftarBarang[idx], qty, subtotal);
            
            char lagi;
            printf("Tambah barang lagi? (y/n): ");
            scanf(" %c", &lagi); 
            
            if (lagi == 'n' || lagi == 'N') {
                selesai = 1;
            }
        }
    }

    if (totalItem > 0) {
        cetakStrukDanBayar(daftarBarang, indeksBarang, jumlahBeli, totalItem);
    }
}

// ==========================================
// 3. FUNGSI UTAMA (MAIN) & MENU
// ==========================================
void tambahBarangAwal() {
    // Fungsi bantuan untuk mengisi data dummy agar bisa langsung dites
    strcpy(daftarBarang[0].nama, "Kopi Susu"); daftarBarang[0].stok = 10; daftarBarang[0].harga = 15000;
    strcpy(daftarBarang[1].nama, "Roti Bakar"); daftarBarang[1].stok = 5;  daftarBarang[1].harga = 20000;
    strcpy(daftarBarang[2].nama, "Air Mineral"); daftarBarang[2].stok = 20; daftarBarang[2].harga = 5000;
    jumlahBarang = 3;
}

int main() {
    int menu;
    tambahBarangAwal(); // Isi data dummy saat program jalan

    do {
        printf("\n==============================\n");
        printf("      SISTEM KASIR TOKO       \n");
        printf("==============================\n");
        printf("1. Transaksi Penjualan\n");
        printf("2. Keluar\n");
        printf("Pilih menu: ");
        scanf("%d", &menu);

        switch(menu) {
            case 1:
                prosesTransaksiPenjualan();
                break;
            case 2:
                printf("Terima kasih!\n");
                break;
            default:
                printf("Menu tidak valid.\n");
        }
    } while (menu != 2);

    return 0;
}