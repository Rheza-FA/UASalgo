#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "tipe_data.h"
#include "util.h"

/* Batas digit dan nilai untuk mencegah integer overflow 32-bit tanpa <limits.h> */
#define BATAS_DIGIT_INTEGER 10
#define BATAS_MAKS_INT32 2147483647LL

/* Prototipe fungsi bantu internal */
static int konversiKeInteger(const char *teks, int *hasil);

/* ==================== IMPLEMENTASI UTILITAS INPUT AMAN ==================== */

/*
 * Mengonversi string menjadi bilangan bulat (int) secara ketat.
 * Menolak string kosong, huruf, bilangan desimal, atau angka yang melampaui int.
 * Return: 1 jika valid, 0 jika tidak valid.
 */
static int konversiKeInteger(const char *teks, int *hasil) {
    int i = 0;
    int negatif = 0;
    int jumlahDigit = 0;
    long long nilai = 0;

    if (teks == NULL || hasil == NULL) {
        return 0;
    }

    while (isspace((unsigned char)teks[i])) {
        i++;
    }

    if (teks[i] == '\0') {
        return 0;
    }

    if (teks[i] == '-') {
        negatif = 1;
        i++;
    } else if (teks[i] == '+') {
        i++;
    }

    if (!isdigit((unsigned char)teks[i])) {
        return 0;
    }

    /* Lewati angka nol di depan agar perhitungan digit akurat */
    while (teks[i] == '0') {
        i++;
    }

    while (isdigit((unsigned char)teks[i])) {
        jumlahDigit++;
        if (jumlahDigit > BATAS_DIGIT_INTEGER) {
            return 0;
        }
        nilai = nilai * 10 + (teks[i] - '0');
        i++;
    }

    while (isspace((unsigned char)teks[i])) {
        i++;
    }

    /* Tolak jika masih ada karakter sisa seperti huruf atau tanda titik */
    if (teks[i] != '\0') {
        return 0;
    }

    if (negatif) {
        nilai = -nilai;
    }

    if (nilai < -BATAS_MAKS_INT32 || nilai > BATAS_MAKS_INT32) {
        return 0;
    }

    *hasil = (int)nilai;
    return 1;
}

/*
 * Membaca satu baris teks dari stdin dengan aman menggunakan fgets(),
 * menghapus newline, dan menguras sisa karakter jika melebihi buffer.
 */
void bacaStringAman(char *buffer, int ukuran) {
    int panjang;
    int karakterSisa;

    if (buffer == NULL || ukuran <= 0) {
        return;
    }

    if (fgets(buffer, ukuran, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    panjang = (int)strlen(buffer);
    if (panjang > 0 && buffer[panjang - 1] == '\n') {
        buffer[panjang - 1] = '\0';
        panjang--;
        if (panjang > 0 && buffer[panjang - 1] == '\r') {
            buffer[panjang - 1] = '\0';
        }
    } else if (!feof(stdin)) {
        /* Input melebihi ukuran buffer, bersihkan sisa baris di stdin */
        while ((karakterSisa = getchar()) != '\n' && karakterSisa != EOF) {
            /* Buang karakter berlebih */
        }
    }
}

/*
 * Meminta input bilangan bulat secara berulang hingga valid dan berada
 * di dalam rentang [min, max].
 */
int bacaIntegerAman(const char *pesan, int min, int max) {
    char buffer[UKURAN_BUFFER_INPUT];
    int nilai;

    while (1) {
        if (pesan != NULL) {
            printf("%s", pesan);
        }

        bacaStringAman(buffer, UKURAN_BUFFER_INPUT);

        if (konversiKeInteger(buffer, &nilai)) {
            if (nilai >= min && nilai <= max) {
                return nilai;
            }
            printf("[PERINGATAN] Masukkan angka antara %d sampai %d.\n", min, max);
        } else {
            if (feof(stdin)) {
                return (0 >= min && 0 <= max) ? 0 : min;
            }
            printf("[PERINGATAN] Input tidak valid! Harap masukkan bilangan bulat.\n");
        }
    }
}

/*
 * Meminta konfirmasi 'y' atau 'n' dari pengguna secara berulang hingga valid.
 */
int bacaKonfirmasi(const char *pesan) {
    char buffer[UKURAN_BUFFER_INPUT];
    int i;
    char pilihan;

    while (1) {
        if (pesan != NULL) {
            printf("%s", pesan);
        }

        bacaStringAman(buffer, UKURAN_BUFFER_INPUT);

        i = 0;
        while (isspace((unsigned char)buffer[i])) {
            i++;
        }

        pilihan = (char)tolower((unsigned char)buffer[i]);
        if (pilihan == 'y' || pilihan == 'n') {
            i++;
            while (isspace((unsigned char)buffer[i])) {
                i++;
            }
            if (buffer[i] == '\0') {
                return (pilihan == 'y') ? 1 : 0;
            }
        }

        if (feof(stdin)) {
            return 0;
        }

        printf("[PERINGATAN] Masukkan 'y' untuk ya atau 'n' untuk tidak.\n");
    }
}
