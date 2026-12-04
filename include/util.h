#ifndef UTIL_H
#define UTIL_H

/* ==================== UTILITAS VALIDASI INPUT ==================== */

/*
 * Membaca satu baris teks dari stdin dengan aman menggunakan fgets(),
 * menghapus karakter newline di akhir, dan membersihkan sisa buffer
 * jika input melebihi ukuran yang disediakan.
 * Parameter:
 *   - buffer : array karakter tujuan penyimpanan string
 *   - ukuran : kapasitas maksimum buffer (termasuk null-terminator)
 */
void bacaStringAman(char *buffer, int ukuran);

/*
 * Meminta input bilangan bulat dari pengguna secara berulang hingga
 * pengguna memasukkan angka bulat valid di dalam rentang [min, max].
 * Aman dari input huruf, simbol, maupun baris kosong.
 * Parameter:
 *   - pesan : teks prompt yang ditampilkan ke layar
 *   - min   : batas nilai minimum yang diperbolehkan (inklusif)
 *   - max   : batas nilai maksimum yang diperbolehkan (inklusif)
 * Return: bilangan bulat valid dalam rentang [min, max].
 */
int bacaIntegerAman(const char *pesan, int min, int max);

/*
 * Meminta konfirmasi ya/tidak ('y' atau 'n') dari pengguna secara aman.
 * Parameter:
 *   - pesan : teks pertanyaan konfirmasi (misalnya "Tambah barang lagi? (y/n): ")
 * Return: 1 jika pengguna memilih 'y'/'Y', 0 jika pengguna memilih 'n'/'N'.
 */
int bacaKonfirmasi(const char *pesan);

#endif
