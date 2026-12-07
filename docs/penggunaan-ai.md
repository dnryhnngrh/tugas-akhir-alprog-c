# Pernyataan Penggunaan AI dan Sumber Belajar

Saya menggunakan bantuan AI (Google Gemini) sebagai asisten diskusi dan pembelajaran selama pengerjaan tugas akhir ini.

* **Bantuan yang saya peroleh:** Memahami pemecahan masalah teknis saat konfigurasi compiler GCC di Windows 11, mendiskusikan struktur modularisasi fungsi serta *struct* dalam bahasa C, menyusun diagram *flowchart* Mermaid, dan merapikan format dokumentasi Markdown agar sesuai dengan struktur repositori tugas.
* **Bagian yang terpengaruh:** Perbaikan penanganan buffer input (`stdin`) pada fungsi input data, penyusunan diagram alur pada `docs/rancangan.md`, serta kerangka penulisan dokumentasi teknis di folder `docs/`.
* **Kontribusi saya:** Menentukan topik dan studi kasus nyata pembagian bobot tugas kelompok, merumuskan formula perhitungan bobot dan ambang batas prioritas (`NORMAL`, `TINGGI`, `KRITIS`), menulis dan menguji langsung seluruh kode sumber di `src/main.c`, serta melakukan verifikasi mandiri terhadap setiap kasus uji.
* **Cara saya memeriksa hasilnya:** Mengompilasi dan menjalankan seluruh baris kode secara mandiri menggunakan compiler C standar, menguji setiap menu dengan berbagai skenario input valid maupun tidak valid, serta memeriksa kesesuaian isi setiap file dokumentasi terhadap ketentuan panduan tugas akhir.

## Ringkasan Interaksi Utama dengan AI

1. **Diskusi Struktur Data & Penanganan Buffer Input C**
   * **Prompt / Pertanyaan:** Meminta penjelasan penyebab input teks (`fgets`) terlewati setelah membaca input angka (`scanf`) pada fungsi tambah tugas serta cara merancang validasi rentang angka.
   * **Ringkasan Keluaran:** Penjelasan mengenai sisa karakter `\n` di dalam *input stream* (`stdin`) dan contoh fungsi kecil untuk membersihkan buffer hingga karakter newline ditemukan.
   * **Keputusan & Verifikasi:** Menerapkan pembersihan buffer pada `src/main.c`, lalu mengujinya langsung dengan memasukkan kombinasi angka di luar rentang dan teks berspasi hingga tidak ada lagi input yang terlewati.

2. **Pemecahan Kendala Kompilasi dan Eksekusi Lokal di Windows 11**
   * **Prompt / Pertanyaan:** Menganalisis penyebab error linker `ld.exe` pada MinGW64 serta pemblokiran eksekusi file `.exe` oleh *Smart App Control* di Windows 11.
   * **Ringkasan Keluaran:** Panduan memindahkan compiler ke direktori tanpa spasi (`C:\mingw64\bin`), mengatur `PATH`, serta alternatif pengujian eksekusi melalui OnlineGDB tanpa menonaktifkan keamanan sistem operasi.
   * **Keputusan & Verifikasi:** Mengikuti langkah pengaturan `PATH` untuk mengecek kompilasi bersih tanpa peringatan dan menjalankan program secara penuh pada lingkungan OnlineGDB untuk memverifikasi seluruh fitur berjalan normal.

3. **Penyusunan Diagram Flowchart dan Struktur Dokumentasi Repositori**
   * **Prompt / Pertanyaan:** Meminta bantuan menyusun diagram *flowchart* alur utama yang ringkas untuk `docs/rancangan.md` serta memeriksa kelengkapan struktur folder `docs/` sesuai panduan tugas.
   * **Ringkasan Keluaran:** Contoh sintaks diagram `mermaid` untuk alur menu utama dan daftar kelengkapan 6 file dokumentasi wajib.
   * **Keputusan & Verifikasi:** Memilih versi *flowchart* alur utama yang ringkas, menyesuaikan seluruh narasi dengan implementasi program saya sendiri, dan memastikan seluruh nama file sesuai struktur yang diminta.
