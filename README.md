# Group Work Allocation & Weighting System

**Nama Lengkap:** Doni Rayhan Nugraha  
**Kelas:** 1B — Mekatronika dan Kecerdasan Buatan  
**Mata Kuliah:** Algoritma dan Pemrograman — Tugas Akhir Individu 

---

## Video Presentasi
Tonton demonstrasi program dan penjelasan kode melalui tautan berikut:
* **https://drive.google.com/file/d/1p4pYgUFbMjVKrieRgrVfou5L8aNwLWMb/view?usp=sharing**

## 1. Ringkasan Masalah, Pengguna, Solusi, dan Batasan
* **Latar Belakang Permasalahan & Calon Pengguna:** Menginjak dunia perkuliahan kita selalu dihadapkan dengan penugasan yang seringkali dilakukan dalam format kelompok, namun bagaimana caranya menciptakan sistem pembagian tugas yang baik dengan penilaiannya yang objektif berdasarkan kesulitan teknis, bobot nilai silabus, dan *deadline*.
* **Solusi:** Program berbasis terminal dalam bahasa C yang menghitung skor bobot objektif setiap sub-tugas menggunakan rumus:
  $$\text{Skor Bobot} = (\text{Tingkat Kesulitan} \times 3) + (\text{Bobot Silabus} \times 4) + \text{Skor Deadline}$$
  Program secara otomatis menentukan prioritas tugas (`NORMAL`, `TINGGI`, `KRITIS`), merekap beban poin per anggota (`OVERLOAD`, `SEIMBANG`, `RINGAN`), mengurutkan prioritas tertinggi, serta mencari tugas per penanggung jawab.
* **Batasan:** Berjalan secara lokal melalui terminal tanpa antarmuka grafis (GUI), koneksi internet, maupun basis data permanen (kapasitas penyimpanan sementara hingga 50 data di memori).

---

## 2. Daftar Fitur dan Pemetaan Konsep (`src/main.c`)
* **Array of Struct:** `struct Tugas` menyimpan kode tugas, nama tugas, penanggung jawab, tingkat kesulitan (1–5), bobot silabus (1–5), sisa hari, skor bobot otomatis, dan label prioritas (dengan 5 data simulasi awal).
* **Modularitas Fungsi (di luar `main()`):**
  * `hitungBobotDanPrioritas()` — Menghitung skor bobot dan menentukan label prioritas.
  * `inisialisasiDataAwal()` — Mengisi 5 data contoh bawaan untuk demonstrasi.
  * `tambahTugas()` — Menambah sub-tugas baru dengan validasi input dan pengecekan kapasitas.
  * `tampilkanSemuaTugas()` — Menampilkan seluruh daftar tugas dalam format tabel terminal.
  * `rekapBebanAnggota()` — Menghitung total beban kerja tiap anggota dibandingkan rata-rata tim.
* **Sorting (`urutkanTugasBubbleSort()`):** Mengimplementasikan algoritma **Bubble Sort** secara *descending* berdasarkan `skorBobot` agar tugas paling mendesak berada di urutan teratas.
* **Searching (`cariTugasAnggota()`):** Mengimplementasikan algoritma **Linear Search** (*case-insensitive*) berdasarkan nama penanggung jawab untuk melihat seluruh beban tugas anggota tertentu.

---

## 3. Lingkungan Pengujian, Kompilasi, dan Cara Menjalankan
* **Compiler & Lingkungan Pengujian:** GCC (MinGW64) & OnlineGDB Standard C Compiler (Terminal CLI).
* **Instruksi Kompilasi & Penyelesaian:**
  ```bash
  gcc src/main.c -o program_tugas
  ./program_tugas