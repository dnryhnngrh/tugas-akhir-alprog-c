# Usulan Masalah: Sistem Pembagian & Bobot Kerja Kelompok

## 1. Konteks dan Calon Pengguna
Masalah ini terjadi di lingkungan perkuliahan pada saat pengerjaan tugas besar atau proyek kelompok. Calon pengguna utama program ini adalah **ketua kelompok dan anggota tim mahasiswa** yang perlu membagi sub-tugas secara adil serta memantau beban kerja masing-masing anggota menjelang tenggat waktu (*deadline*).

## 2. Permasalahan dan Penanganan Saat Ini
Selama ini, pembagian tugas kelompok sering kali hanya didasarkan pada jumlah item pekerjaan (misalnya setiap orang mendapat 2 tugas), tanpa mempertimbangkan tingkat kerumitan teknis, bobot nilai di silabus, dan kedekatan tenggat waktu. Akibatnya, ada anggota yang terlihat mendapat sedikit tugas tetapi bebannya sangat berat (*overload*), sementara anggota lain mendapat tugas ringan. Proses evaluasi beban ini biasanya hanya dilakukan lewat diskusi lisan atau catatan pesan singkat yang tidak terukur.

## 3. Bukti Tahap Empathize (Pengamatan & Pengalaman)
Berdasarkan pengalaman langsung dalam mengerjakan proyek kelompok perkuliahan, sering muncul keluhan di akhir minggu pengerjaan karena satu bagian kode atau laporan ternyata memakan waktu tiga kali lipat lebih lama dibanding bagian lainnya. Ketika anggota diminta membantu, tim kesulitan menentukan tugas mana yang paling mendesak (*kritis*) untuk diprioritaskan terlebih dahulu karena tidak ada indikator skor yang objektif.

## 4. Solusi dan Manfaat Program
Program berbasis terminal dalam bahasa C ini membantu mengukur beban kerja setiap sub-tugas secara objektif menggunakan rumus pembobotan terstruktur:
$$\text{Skor Bobot} = (\text{Tingkat Kesulitan} \times 3) + (\text{Bobot Silabus} \times 4) + \text{Skor Deadline}$$

Manfaat yang dihasilkan:
* Menentukan kategori prioritas tugas secara otomatis (`NORMAL`, `TINGGI`, `KRITIS`).
* Menghitung akumulasi beban poin tiap anggota dan mendeteksi ketimpangan beban (`OVERLOAD`, `SEIMBANG`, `RINGAN`).
* Memudahkan pengambilan keputusan urutan pengerjaan dan pencarian tanggung jawab anggota.

## 5. Batasan Masalah
* Program berjalan secara lokal di terminal tanpa koneksi internet maupun basis data eksternal.
* Kapasitas penyimpanan menggunakan array statis di memori (maksimal 20–50 data sub-tugas dalam satu sesi).
* Program berfokus pada perhitungan bobot, pengurutan prioritas, dan pencarian tugas per anggota (tidak mencakup fitur pengiriman notifikasi otomatis atau manajemen file lampiran).

## 6. Rencana Data, Sorting, dan Searching
* **Data yang Diolah:** Kode tugas, nama sub-tugas, nama penanggung jawab, tingkat kesulitan (1–5), bobot silabus (1–5), sisa hari menuju deadline, skor bobot, dan label prioritas.
* **Sorting (Bubble Sort):** Mengurutkan daftar tugas dari skor bobot tertinggi ke terendah agar tim langsung melihat pekerjaan paling kritis di urutan teratas.
* **Searching (Linear Search):** Mencari seluruh tugas yang dipegang oleh seorang anggota berdasarkan nama penanggung jawab untuk mengevaluasi beban individunya.