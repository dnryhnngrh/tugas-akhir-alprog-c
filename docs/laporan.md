# Laporan Akhir Proyek: Sistem Pembagian & Bobot Kerja Kelompok

## 1. Analisis Masalah dan Bukti Empathize
* **Konteks & Pengguna:** Proyek ini ditujukan bagi mahasiswa yang mengerjakan tugas besar atau proyek kelompok perkuliahan, khususnya ketua tim dan anggota yang perlu membagi pekerjaan secara adil dan memantau prioritas pengerjaan.
* **Permasalahan:** Pembagian tugas sering dilakukan hanya berdasarkan jumlah item pekerjaan tanpa memperhitungkan kerumitan teknis, bobot nilai di silabus, dan kedekatan tenggat waktu (*deadline*). Akibatnya, beban kerja tim menjadi timpang dan pekerjaan mendesak sering terlambat ditangani.
* **Bukti Tahap Empathize:** Berdasarkan pengalaman langsung pada tugas kelompok sebelumnya, satu anggota sering mengalami kelebihan beban (*overload*) karena memegang bagian pemrograman inti yang rumit dan mendekati *deadline*, sementara anggota lain memegang bagian administratif dengan jumlah item sama. Tim juga kesulitan menentukan pekerjaan mana yang harus dibantu lebih dulu karena tidak ada indikator prioritas yang terukur.

## 2. Solusi dan Batasan Program
Program berbasis terminal dalam bahasa C ini menyelesaikan masalah tersebut dengan menghitung skor bobot objektif untuk setiap sub-tugas:
$$\text{Skor Bobot} = (\text{Tingkat Kesulitan} \times 3) + (\text{Bobot Silabus} \times 4) + \text{Skor Deadline}$$

* **Skor Deadline:** `10` poin jika sisa hari $\le 2$, `5` poin jika $3 - 7$ hari, dan `2` poin jika $> 7$ hari.
* **Kategori Prioritas:** `KRITIS` ($\ge 35$), `TINGGI` ($25 - 34$), dan `NORMAL` ($< 25$).

**Batasan Program:**
* Berjalan secara lokal melalui terminal (CLI) tanpa antarmuka grafis (GUI), internet, maupun basis data eksternal.
* Data disimpan sementara di memori utama menggunakan *array statis* (tidak disimpan permanen ke file eksternal setelah program ditutup).

## 3. Rancangan Data dan Pembagian Fungsi
Data sub-tugas direpresentasikan menggunakan `struct Tugas` yang menyimpan kode tugas, nama tugas, nama penanggung jawab, tingkat kesulitan (1–5), bobot silabus (1–5), sisa hari, skor bobot otomatis, dan label prioritas. Seluruh data dikelola dalam *array of struct* berkapasitas hingga 50 data (dengan 5 data contoh bawaan).

Program dibagi menjadi 7 fungsi modular di luar `main()`:
1. `hitungBobotDanPrioritas()`: Menghitung skor akhir dan label prioritas tugas.
2. `inisialisasiDataAwal()`: Memuat 5 data simulasi awal saat program dimulai.
3. `tambahTugas()`: Menambahkan sub-tugas baru beserta validasi input.
4. `tampilkanSemuaTugas()`: Menampilkan seluruh tugas dalam format tabel terminal.
5. `rekapBebanAnggota()`: Menghitung total poin tiap anggota dan membandingkannya dengan rata-rata tim (`OVERLOAD`, `SEIMBANG`, `RINGAN`).
6. `urutkanTugasBubbleSort()`: Mengurutkan tugas dari bobot tertinggi ke terendah.
7. `cariTugasAnggota()`: Mencari tugas milik anggota tertentu tanpa membedakan huruf besar/kecil.

## 4. Pemilihan Algoritma Sorting dan Searching
* **Sorting — Bubble Sort (Descending):** Dipilih karena jumlah sub-tugas dalam satu proyek kelompok mahasiswa umumnya berkisar antara 5 hingga 50 item. Pada skala data kecil tersebut, *Bubble Sort* memiliki implementasi yang sederhana, stabil, tidak memerlukan memori tambahan (*in-place*), dan sangat efektif mengurutkan prioritas tertinggi ke urutan teratas.
* **Searching — Linear Search (Case-Insensitive):** Dipilih karena pencarian dilakukan berdasarkan **nama penanggung jawab** yang tidak selalu terurut secara alfabetis (data diurutkan berdasarkan `skorBobot`, bukan nama). *Linear Search* memungkinkan pemeriksaan seluruh elemen array dari awal hingga akhir untuk mengumpulkan semua tugas yang dipegang oleh satu anggota sekaligus.

## 5. Keterbatasan Program
* Belum mendukung fitur penyuntingan (*edit*) atau penghapusan (*delete*) sub-tugas yang sudah diinput.
* Data tidak tersimpan secara persisten setelah pengguna keluar dari terminal.