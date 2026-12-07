# Rancangan Teknis Program

## 1. Rancangan Struktur Data (`struct`)
Program menyimpan setiap entitas sub-tugas ke dalam `struct Tugas` yang dikelola menggunakan *array of struct*:

```c
typedef struct {
    char kode[10];            // Kode unik tugas (misal: T01)
    char namaTugas[100];      // Deskripsi singkat sub-tugas
    char penanggungJawab[50]; // Nama anggota kelompok
    int kesulitan;            // Skala 1 - 5
    int bobotSilabus;         // Skala 1 - 5
    int sisaHari;             // Sisa hari menuju deadline (>= 0)
    int skorBobot;            // Hasil kalkulasi bobot otomatis
    char prioritas[15];       // Kategori: NORMAL, TINGGI, KRITIS
} Tugas;