#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_TUGAS 25

// Struktur data untuk setiap sub-tugas kelompok
typedef struct {
    char kode[10];
    char namaTugas[50];
    char penanggungJawab[30];
    int kesulitan;        // Skala 1 - 5
    int bobotSilabus;     // Skala 1 - 5
    int sisaHariDeadline; // Dalam hari (>= 0)
    int skorBobot;        // Hasil pengolahan: total bobot
    char prioritas[15];   // Hasil pengolahan: Kritis / Tinggi / Normal
} TugasKelompok;

// Deklarasi 6 fungsi buatan sendiri di luar main()
void inisialisasiDataContoh(TugasKelompok daftar[], int *jumlah);
void hitungBobotDanPrioritas(TugasKelompok *t);
void tambahTugas(TugasKelompok daftar[], int *jumlah);
void tampilkanDaftarTugas(TugasKelompok daftar[], int jumlah);
void rekapBebanAnggota(TugasKelompok daftar[], int jumlah);
void urutkanTugasByBobot(TugasKelompok daftar[], int jumlah);
void cariTugasByAnggota(TugasKelompok daftar[], int jumlah);
void bersihkanBuffer();

int main() {
    TugasKelompok daftarTugas[MAX_TUGAS];
    int jumlahTugas = 0;
    int pilihan;

    // Memuat 5 data contoh otomatis agar siap didemonstrasikan
    inisialisasiDataContoh(daftarTugas, &jumlahTugas);

    do {
        printf("\n======================================================\n");
        printf("   SISTEM PEMBAGIAN & BOBOT KERJA KELOMPOK (ALPROG C) \n");
        printf("======================================================\n");
        printf("1. Tambah Sub-Tugas Baru\n");
        printf("2. Tampilkan Semua Daftar Tugas\n");
        printf("3. Rekap & Analisis Beban Kerja per Anggota\n");
        printf("4. Urutkan Tugas (Bobot Tertinggi ke Terendah)\n");
        printf("5. Cari Tugas Berdasarkan Nama Anggota\n");
        printf("0. Keluar Program\n");
        printf("------------------------------------------------------\n");
        printf("Pilih menu (0-5): ");

        // Validasi jika input bukan angka
        if (scanf("%d", &pilihan) != 1) {
            printf("[ERROR] Input tidak valid! Harap masukkan angka 0-5.\n");
            bersihkanBuffer();
            pilihan = -1;
            continue;
        }
        bersihkanBuffer();

        switch (pilihan) {
            case 1:
                tambahTugas(daftarTugas, &jumlahTugas);
                break;
            case 2:
                tampilkanDaftarTugas(daftarTugas, jumlahTugas);
                break;
            case 3:
                rekapBebanAnggota(daftarTugas, jumlahTugas);
                break;
            case 4:
                urutkanTugasByBobot(daftarTugas, jumlahTugas);
                break;
            case 5:
                cariTugasByAnggota(daftarTugas, jumlahTugas);
                break;
            case 0:
                printf("\nTerima kasih! Program selesai.\n");
                break;
            default:
                printf("[ERROR] Pilihan menu tidak tersedia! Pilih 0-5.\n");
        }
    } while (pilihan != 0);

    return 0;
}

// Fungsi bantu membersihkan sisa enter di input
void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// 1. Fungsi menghitung skor bobot dan menentukan status prioritas
void hitungBobotDanPrioritas(TugasKelompok *t) {
    int skorDeadline = 0;
    if (t->sisaHariDeadline <= 2) {
        skorDeadline = 10; // Sangat mepet
    } else if (t->sisaHariDeadline <= 5) {
        skorDeadline = 5;  // Menengah
    } else {
        skorDeadline = 2;  // Masih lama
    }

    // Rumus pembobotan: Kesulitan (x3) + Bobot Silabus (x4) + Urgensi Deadline
    t->skorBobot = (t->kesulitan * 3) + (t->bobotSilabus * 4) + skorDeadline;

    if (t->skorBobot >= 35) {
        strcpy(t->prioritas, "KRITIS");
    } else if (t->skorBobot >= 25) {
        strcpy(t->prioritas, "TINGGI");
    } else {
        strcpy(t->prioritas, "NORMAL");
    }
}

// 2. Fungsi mengisi 5 data contoh awal (simulasi/anonim)
void inisialisasiDataContoh(TugasKelompok daftar[], int *jumlah) {
    TugasKelompok contoh[5] = {
        {"T01", "Analisis Masalah & Empathize", "Andi", 2, 4, 7, 0, ""},
        {"T02", "Perancangan Struct & Flowchart", "Budi", 3, 4, 5, 0, ""},
        {"T03", "Implementasi Coding & Sorting", "Citra", 5, 5, 2, 0, ""},
        {"T04", "Pengujian 6 Skenario & Laporan", "Andi", 3, 5, 3, 0, ""},
        {"T05", "Pembuatan Video Presentasi", "Doni", 2, 3, 1, 0, ""}
    };

    for (int i = 0; i < 5; i++) {
        hitungBobotDanPrioritas(&contoh[i]);
        daftar[i] = contoh[i];
    }
    *jumlah = 5;
}

// 3. Fungsi menambah data tugas dengan validasi kapasitas & rentang nilai
void tambahTugas(TugasKelompok daftar[], int *jumlah) {
    if (*jumlah >= MAX_TUGAS) {
        printf("\n[PERINGATAN] Kapasitas tugas sudah penuh (Maksimal %d tugas)!\n", MAX_TUGAS);
        return;
    }

    TugasKelompok baru;
    printf("\n--- Tambah Sub-Tugas Baru ---\n");
    printf("Kode Tugas (misal T06)        : ");
    fgets(baru.kode, sizeof(baru.kode), stdin);
    baru.kode[strcspn(baru.kode, "\n")] = 0;

    printf("Nama Sub-Tugas                : ");
    fgets(baru.namaTugas, sizeof(baru.namaTugas), stdin);
    baru.namaTugas[strcspn(baru.namaTugas, "\n")] = 0;

    printf("Nama Penanggung Jawab         : ");
    fgets(baru.penanggungJawab, sizeof(baru.penanggungJawab), stdin);
    baru.penanggungJawab[strcspn(baru.penanggungJawab, "\n")] = 0;

    // Validasi rentang kesulitan (1-5)
    do {
        printf("Tingkat Kesulitan (1-5)       : ");
        if (scanf("%d", &baru.kesulitan) != 1 || baru.kesulitan < 1 || baru.kesulitan > 5) {
            printf("[ERROR] Nilai kesulitan harus angka antara 1 sampai 5!\n");
            bersihkanBuffer();
            baru.kesulitan = 0;
        }
    } while (baru.kesulitan < 1 || baru.kesulitan > 5);
    bersihkanBuffer();

    // Validasi rentang bobot silabus (1-5)
    do {
        printf("Bobot Nilai di Silabus (1-5)  : ");
        if (scanf("%d", &baru.bobotSilabus) != 1 || baru.bobotSilabus < 1 || baru.bobotSilabus > 5) {
            printf("[ERROR] Nilai bobot silabus harus angka antara 1 sampai 5!\n");
            bersihkanBuffer();
            baru.bobotSilabus = 0;
        }
    } while (baru.bobotSilabus < 1 || baru.bobotSilabus > 5);
    bersihkanBuffer();

    // Validasi sisa hari deadline (>= 0)
    do {
        printf("Sisa Hari Menuju Deadline     : ");
        if (scanf("%d", &baru.sisaHariDeadline) != 1 || baru.sisaHariDeadline < 0) {
            printf("[ERROR] Sisa hari tidak boleh negatif!\n");
            bersihkanBuffer();
            baru.sisaHariDeadline = -1;
        }
    } while (baru.sisaHariDeadline < 0);
    bersihkanBuffer();

    hitungBobotDanPrioritas(&baru);
    daftar[*jumlah] = baru;
    (*jumlah)++;

    printf("[SUKSES] Tugas '%s' berhasil ditambahkan (Skor Bobot: %d | Prioritas: %s).\n",
           baru.namaTugas, baru.skorBobot, baru.prioritas);
}

// 4. Fungsi menampilkan tabel seluruh daftar tugas
void tampilkanDaftarTugas(TugasKelompok daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[INFO] Belum ada data tugas yang tersimpan.\n");
        return;
    }

    printf("\n=========================================================================================\n");
    printf("%-5s | %-28s | %-10s | %-4s | %-4s | %-4s | %-5s | %-8s\n",
           "Kode", "Nama Sub-Tugas", "PJ", "Sul", "Sil", "H-dl", "Bobot", "Status");
    printf("-----------------------------------------------------------------------------------------\n");
    for (int i = 0; i < jumlah; i++) {
        printf("%-5s | %-28s | %-10s | %-4d | %-4d | %-4d | %-5d | %-8s\n",
               daftar[i].kode,
               daftar[i].namaTugas,
               daftar[i].penanggungJawab,
               daftar[i].kesulitan,
               daftar[i].bobotSilabus,
               daftar[i].sisaHariDeadline,
               daftar[i].skorBobot,
               daftar[i].prioritas);
    }
    printf("=========================================================================================\n");
    printf("Ket: Sul = Kesulitan (1-5), Sil = Bobot Silabus (1-5), H-dl = Sisa Hari Deadline\n");
}

// 5. Fungsi pengolahan bermakna: Rekap total beban per anggota & deteksi overload
void rekapBebanAnggota(TugasKelompok daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[INFO] Data kosong, tidak ada beban kerja yang dapat direkap.\n");
        return;
    }

    char namaUnik[MAX_TUGAS][30];
    int totalSkor[MAX_TUGAS] = {0};
    int jumlahTugasAnggota[MAX_TUGAS] = {0};
    int jumlahAnggota = 0;
    int totalSemuaBobot = 0;

    for (int i = 0; i < jumlah; i++) {
        totalSemuaBobot += daftar[i].skorBobot;
        int indeksDitemukan = -1;

        for (int j = 0; j < jumlahAnggota; j++) {
            if (strcmp(namaUnik[j], daftar[i].penanggungJawab) == 0) {
                indeksDitemukan = j;
                break;
            }
        }

        if (indeksDitemukan == -1) {
            strcpy(namaUnik[jumlahAnggota], daftar[i].penanggungJawab);
            totalSkor[jumlahAnggota] = daftar[i].skorBobot;
            jumlahTugasAnggota[jumlahAnggota] = 1;
            jumlahAnggota++;
        } else {
            totalSkor[indeksDitemukan] += daftar[i].skorBobot;
            jumlahTugasAnggota[indeksDitemukan]++;
        }
    }

    float rataRata = (float)totalSemuaBobot / jumlahAnggota;

    printf("\n==============================================================\n");
    printf("             REKAP & ANALISIS BEBAN KERJA ANGGOTA             \n");
    printf("==============================================================\n");
    printf("Total Bobot Proyek: %d | Rata-rata Beban Ideal: %.1f poin\n", totalSemuaBobot, rataRata);
    printf("--------------------------------------------------------------\n");
    printf("%-15s | %-12s | %-12s | %-15s\n", "Nama Anggota", "Jml Tugas", "Total Bobot", "Evaluasi Beban");
    printf("--------------------------------------------------------------\n");

    for (int i = 0; i < jumlahAnggota; i++) {
        char evaluasi[20];
        if (totalSkor[i] > rataRata + 5) {
            strcpy(evaluasi, "OVERLOAD (Berat)");
        } else if (totalSkor[i] < rataRata - 5) {
            strcpy(evaluasi, "RINGAN");
        } else {
            strcpy(evaluasi, "SEIMBANG");
        }
        printf("%-15s | %-12d | %-12d | %-15s\n",
               namaUnik[i], jumlahTugasAnggota[i], totalSkor[i], evaluasi);
    }
    printf("==============================================================\n");
}

// 6. Fungsi Sorting: Bubble Sort Descending berdasarkan Skor Bobot
void urutkanTugasByBobot(TugasKelompok daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[INFO] Data kosong, tidak ada yang bisa diurutkan.\n");
        return;
    }

    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if (daftar[j].skorBobot < daftar[j + 1].skorBobot) {
                TugasKelompok temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }

    printf("\n[SUKSES] Daftar tugas berhasil diurutkan dari Bobot Tertinggi ke Terendah!\n");
    tampilkanDaftarTugas(daftar, jumlah);
}

// 7. Fungsi Searching: Linear Search berdasarkan Nama Penanggung Jawab
void cariTugasByAnggota(TugasKelompok daftar[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[INFO] Data kosong, pencarian tidak dapat dilakukan.\n");
        return;
    }

    char target[30];
    printf("\nMasukkan nama anggota yang dicari: ");
    fgets(target, sizeof(target), stdin);
    target[strcspn(target, "\n")] = 0;

    int ditemukan = 0;
    int totalBobotAnggota = 0;

    printf("\n--- Hasil Pencarian untuk '%s' ---\n", target);
    for (int i = 0; i < jumlah; i++) {
        // Menggunakan strcasecmp / perbandingan case-insensitive sederhana
        if (strcasecmp(daftar[i].penanggungJawab, target) == 0) {
            printf("- [%s] %s | Kesulitan: %d | Silabus: %d | H-%d | Bobot: %d (%s)\n",
                   daftar[i].kode, daftar[i].namaTugas, daftar[i].kesulitan,
                   daftar[i].bobotSilabus, daftar[i].sisaHariDeadline,
                   daftar[i].skorBobot, daftar[i].prioritas);
            totalBobotAnggota += daftar[i].skorBobot;
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("[INFO] Tidak ditemukan tugas atas nama '%s'.\n", target);
    } else {
        printf("Total: %d tugas ditemukan dengan akumulasi bobot %d poin.\n", ditemukan, totalBobotAnggota);
    }
}