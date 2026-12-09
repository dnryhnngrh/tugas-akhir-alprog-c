# Catatan Proses Pengembangan (Development Log)

## Entri 1 — Perancangan Masalah dan Struktur Data
**Tahap 1: Analisis Masalah & Pemodelan Data**
* **Penyelesaian masalah:** Mengidentifikasi masalah yang terjadi di penugasan kelompok, mengidentifikasi  ketimpangan pembagian tugas kelompok dan merancang entitas `struct Tugas` beserta rumus pembobotan berbasis tingkat kesulitan, bobot silabus, dan sisa hari menuju tenggat waktu.
* **Keputusan Teknis:** Menambahkan 5 data contoh otomatis (`inisialisasiDataAwal`) saat program pertama kali dijalankan agar seluruh fitur (tampil, rekap beban, sorting, searching) dapat langsung diuji tanpa harus mengetik banyak data dari nol setiap kali menjalankan program.

## Entri 2 — Implementasi Algoritma Sorting, Searching, dan Validasi Input
* **Tahap 2: Pengkodean Fitur Inti**
* **Pekerjaan yang Dilakukan:** Mengimplementasikan fungsi `urutkanTugasBubbleSort()` secara *descending*, `cariTugasAnggota()` dengan perbandingan *case-insensitive*, serta fungsi `rekapBebanAnggota()` untuk mendeteksi status `OVERLOAD` dibanding rata-rata beban tim.
* **Kendala & Perubahan:** Saat menguji input berurutan antara `scanf` angka dan `fgets` string, karakter newline (`\n`) sempat tertinggal di buffer sehingga input nama tugas terlewati. Masalah ini diperbaiki dengan menambahkan fungsi pembersih buffer input setelah pembacaan angka serta validasi rentang nilai (1–5).

## Entri 3 — Kompilasi Lintas Lingkungan dan Penyusunan Dokumentasi
* **Tahap 3: Pengujian Akhir & Dokumentasi Repositori**
* **Pekerjaan yang Dilakukan:** Melakukan pengujian kompilasi dan eksekusi menyeluruh terhadap 6 skenario uji serta menyusun struktur dokumentasi repositori di folder `docs/`.
* **Kendala & Perubahan:** Kebijakan keamanan *Smart App Control* pada Windows 11 memblokir eksekusi file `.exe` lokal hasil kompilasi baru. Solusinya adalah merapikan instalasi compiler di direktori bebas spasi (`C:\mingw64\bin`) serta memverifikasi eksekusi penuh melalui compiler C standar daring (OnlineGDB) dan menambahkan file `.gitignore` agar file `.exe` tidak ikut terunggah ke GitHub.