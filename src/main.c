#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TUGAS 20
#define MIN_CONTOH 5
#define MAX_KODE 16
#define MAX_JUDUL 64

typedef struct {
    int id;
    char kode_mk[MAX_KODE];
    char judul[MAX_JUDUL];
    int sks;
    int sisa_hari;
    int estimasi_jam;
    int jam_selesai;
    float skor_prioritas;
} TugasBelajar;

/* Prototipe fungsi */
void bersihkan_buffer_input(void);
void muat_data_contoh(TugasBelajar data[], int *jumlah);
static float hitung_skor_satu_tugas(const TugasBelajar *t);
void hitung_prioritas_semua(TugasBelajar data[], int jumlah);
void tentukan_status(const TugasBelajar *t, char *status_out, size_t ukuran_out);
int baca_int_rentang(const char *label, int min_val, int max_val);
void baca_teks(const char *label, char *out, size_t ukuran);
int cari_indeks_id(const TugasBelajar data[], int jumlah, int id);
void tampilkan_daftar_id_terpakai(const TugasBelajar data[], int jumlah);
void tambah_tugas(TugasBelajar data[], int *jumlah);
void tampilkan_tugas(const TugasBelajar data[], int jumlah);
void rekap_beban_belajar(const TugasBelajar data[], int jumlah);
void urutkan_berdasarkan_skor(TugasBelajar data[], int jumlah);
void urutkan_berdasarkan_id(TugasBelajar data[], int jumlah);
void cari_berdasarkan_kode_mk(const TugasBelajar data[], int jumlah);
void cari_berdasarkan_id_binary(const TugasBelajar data[], int jumlah);
void tampilkan_menu(void);

int main(void) {
    TugasBelajar daftar_tugas[MAX_TUGAS];
    int jumlah_tugas = 0;
    int pilihan;

    muat_data_contoh(daftar_tugas, &jumlah_tugas);
    hitung_prioritas_semua(daftar_tugas, jumlah_tugas);

    do {
        tampilkan_menu();
        pilihan = baca_int_rentang("Pilih menu (0-7): ", 0, 7);

        switch (pilihan) {
            case 1:
                tambah_tugas(daftar_tugas, &jumlah_tugas);
                break;
            case 2:
                tampilkan_tugas(daftar_tugas, jumlah_tugas);
                break;
            case 3:
                rekap_beban_belajar(daftar_tugas, jumlah_tugas);
                break;
            case 4:
                urutkan_berdasarkan_skor(daftar_tugas, jumlah_tugas);
                tampilkan_tugas(daftar_tugas, jumlah_tugas);
                break;
            case 5:
                cari_berdasarkan_kode_mk(daftar_tugas, jumlah_tugas);
                break;
            case 6:
                cari_berdasarkan_id_binary(daftar_tugas, jumlah_tugas);
                break;
            case 7:
                muat_data_contoh(daftar_tugas, &jumlah_tugas);
                hitung_prioritas_semua(daftar_tugas, jumlah_tugas);
                break;
            case 0:
                printf("\nProgram selesai. Semangat mengatur beban belajar mandirimu!\n");
                break;
            default:
                printf("\nPilihan tidak valid.\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}

void bersihkan_buffer_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* buang karakter berlebih sampai newline */
    }
}

int baca_int_rentang(const char *label, int min_val, int max_val) {
    int nilai;
    int status;

    while (1) {
        printf("%s", label);
        status = scanf("%d", &nilai);
        bersihkan_buffer_input();

        if (status != 1) {
            printf("Input harus berupa angka bulat. Coba lagi.\n");
        } else if (nilai < min_val || nilai > max_val) {
            printf("Nilai harus berada pada rentang %d sampai %d. Coba lagi.\n", min_val, max_val);
        } else {
            return nilai;
        }
    }
}

void baca_teks(const char *label, char *out, size_t ukuran) {
    while (1) {
        printf("%s", label);
        if (fgets(out, (int)ukuran, stdin) == NULL) {
            out[0] = '\0';
            return;
        }
        out[strcspn(out, "\n")] = '\0';

        int ada_non_spasi = 0;
        for (size_t i = 0; out[i] != '\0'; i++) {
            if (!isspace((unsigned char)out[i])) {
                ada_non_spasi = 1;
                break;
            }
        }

        if (strlen(out) == 0 || !ada_non_spasi) {
            printf("Input tidak boleh kosong atau hanya spasi. Coba lagi.\n");
        } else {
            return;
        }
    }
}

void muat_data_contoh(TugasBelajar data[], int *jumlah) {
    TugasBelajar contoh[MIN_CONTOH] = {
        {101, "AI200", "Implementasi Struct, Sorting, dan Searching", 4, 2, 12, 4, 0.0f},
        {102, "AI201", "Analisis Karakteristik Dioda dan Transistor", 4, 5, 8, 6, 0.0f},
        {103, "AI202", "Analisis Arus Simpul dan Tegangan Mesh", 4, 1, 10, 2, 0.0f},
        {104, "AI204", "Latihan Persamaan Diferensial dan Matriks", 4, 7, 6, 0, 0.0f},
        {105, "KU100", "Ringkasan Kajian dan Studi Kasus Modul", 2, 3, 14, 5, 0.0f}
    };

    *jumlah = 0;
    for (int i = 0; i < MIN_CONTOH && *jumlah < MAX_TUGAS; i++) {
        data[*jumlah] = contoh[i];
        (*jumlah)++;
    }
    printf("\n[Info] %d data contoh berhasil dimuat (kapasitas: %d/%d).\n",
           *jumlah, *jumlah, MAX_TUGAS);
}

/*
- Formula Skor Prioritas Beban Belajar Mandiri:
- Skor = Faktor Deadline + (SKS * 10) + (Sisa Jam * 2)
- - Faktor Deadline: 50.0 jika sisa_hari <= 0, selain itu 100.0 / sisa_hari
- - Sisa Jam: max(0, estimasi_jam - jam_selesai)
 */
static float hitung_skor_satu_tugas(const TugasBelajar *t) {
    int sisa_jam = t->estimasi_jam - t->jam_selesai;
    float faktor_deadline;

    if (sisa_jam < 0) {
        sisa_jam = 0;
    }

    if (t->sisa_hari <= 0) {
        faktor_deadline = 50.0f;
    } else {
        faktor_deadline = 100.0f / (float)t->sisa_hari;
    }

    return faktor_deadline + ((float)t->sks * 10.0f) + ((float)sisa_jam * 2.0f);
}

void hitung_prioritas_semua(TugasBelajar data[], int jumlah) {
    for (int i = 0; i < jumlah; i++) {
        data[i].skor_prioritas = hitung_skor_satu_tugas(&data[i]);
    }
}

void tentukan_status(const TugasBelajar *t, char *status_out, size_t ukuran_out) {
    int sisa_jam = t->estimasi_jam - t->jam_selesai;
    if (sisa_jam < 0) {
        sisa_jam = 0;
    }

    if (sisa_jam == 0) {
        snprintf(status_out, ukuran_out, "SELESAI");
    } else if (t->sisa_hari <= 1 || t->skor_prioritas >= 80.0f) {
        snprintf(status_out, ukuran_out, "KRITIS");
    } else if (t->sisa_hari <= 3 || t->skor_prioritas >= 55.0f) {
        snprintf(status_out, ukuran_out, "PRIORITAS TINGGI");
    } else if (t->skor_prioritas >= 35.0f) {
        snprintf(status_out, ukuran_out, "SEDANG");
    } else {
        snprintf(status_out, ukuran_out, "AMAN");
    }
}

int cari_indeks_id(const TugasBelajar data[], int jumlah, int id) {
    for (int i = 0; i < jumlah; i++) {
        if (data[i].id == id) {
            return i;
        }
    }
    return -1;
}

void tampilkan_daftar_id_terpakai(const TugasBelajar data[], int jumlah) {
    if (jumlah == 0) {
        printf("ID terpakai saat ini          : (belum ada)\n");
        return;
    }

    TugasBelajar salinan[MAX_TUGAS];
    for (int i = 0; i < jumlah; i++) {
        salinan[i] = data[i];
    }
    urutkan_berdasarkan_id(salinan, jumlah);

    printf("ID terpakai saat ini          : ");
    for (int i = 0; i < jumlah; i++) {
        printf("%d", salinan[i].id);
        if (i < jumlah - 1) {
            printf(", ");
        }
    }
    printf("\n");
}

void tambah_tugas(TugasBelajar data[], int *jumlah) {
    if (*jumlah >= MAX_TUGAS) {
        printf("\n[Peringatan] Kapasitas penuh (%d/%d data). Tidak bisa menambah tugas baru.\n",
               *jumlah, MAX_TUGAS);
        return;
    }

    TugasBelajar baru;
    printf("\n--- Tambah Data Tugas & Beban Belajar Mandiri ---\n");
    tampilkan_daftar_id_terpakai(data, *jumlah);

    while (1) {
        baru.id = baca_int_rentang("ID Tugas (1 - 9999): ", 1, 9999);
        if (cari_indeks_id(data, *jumlah, baru.id) != -1) {
            printf("ID %d sudah digunakan. Masukkan ID lain.\n", baru.id);
        } else {
            break;
        }
    }

    baca_teks("Kode Mata Kuliah (maks 15 karakter): ", baru.kode_mk, sizeof(baru.kode_mk));
    for (size_t i = 0; baru.kode_mk[i] != '\0'; i++) {
        baru.kode_mk[i] = (char)toupper((unsigned char)baru.kode_mk[i]);
    }

    baca_teks("Judul Tugas / Sesi Belajar Mandiri: ", baru.judul, sizeof(baru.judul));
    baru.sks = baca_int_rentang("Bobot SKS (1 - 6): ", 1, 6);
    baru.sisa_hari = baca_int_rentang("Sisa Hari Menuju Deadline (0 - 60): ", 0, 60);
    baru.estimasi_jam = baca_int_rentang("Estimasi Jam Belajar Mandiri (1 - 100): ", 1, 100);
    baru.jam_selesai = baca_int_rentang("Jam Belajar Sudah Selesai (0 - estimasi): ", 0, baru.estimasi_jam);
    baru.skor_prioritas = hitung_skor_satu_tugas(&baru);

    data[*jumlah] = baru;
    (*jumlah)++;

    printf("[Sukses] Tugas '%s' ditambahkan (Skor Prioritas: %.2f).\n",
           baru.judul, baru.skor_prioritas);
}

void tampilkan_tugas(const TugasBelajar data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[Info] Belum ada data tugas tersimpan.\n");
        return;
    }

    char status[24];
    int sisa_jam;

    printf("\n=== DAFTAR BEBAN BELAJAR MANDIRI & SKOR PRIORITAS (%d/%d) ===\n", jumlah, MAX_TUGAS);
    printf("%-4s | %-7s | %-32s | %-3s | %-4s | %-11s | %-6s | %-16s\n",
           "ID", "MK", "JUDUL TUGAS", "SKS", "HARI", "SISA/EST JAM", "SKOR", "STATUS");
    printf("--------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        sisa_jam = data[i].estimasi_jam - data[i].jam_selesai;
        if (sisa_jam < 0) {
            sisa_jam = 0;
        }
        tentukan_status(&data[i], status, sizeof(status));

        printf("%-4d | %-7s | %-32.32s | %-3d | %-4d | %3d/%-4d jam | %6.2f | %-16s\n",
               data[i].id,
               data[i].kode_mk,
               data[i].judul,
               data[i].sks,
               data[i].sisa_hari,
               sisa_jam,
               data[i].estimasi_jam,
               data[i].skor_prioritas,
               status);
    }
}

void rekap_beban_belajar(const TugasBelajar data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[Info] Belum ada data untuk direkap.\n");
        return;
    }

    int total_estimasi = 0;
    int total_selesai = 0;
    int total_sisa_jam = 0;
    int total_sisa_hari = 0;
    int jumlah_kritis = 0;
    int jumlah_selesai = 0;
    float total_skor = 0.0f;
    char status[24];

    for (int i = 0; i < jumlah; i++) {
        int sisa = data[i].estimasi_jam - data[i].jam_selesai;
        if (sisa < 0) {
            sisa = 0;
        }
        total_estimasi += data[i].estimasi_jam;
        total_selesai += data[i].jam_selesai;
        total_sisa_jam += sisa;
        total_sisa_hari += data[i].sisa_hari;
        total_skor += data[i].skor_prioritas;

        tentukan_status(&data[i], status, sizeof(status));
        if (strcmp(status, "KRITIS") == 0) {
            jumlah_kritis++;
        } else if (strcmp(status, "SELESAI") == 0) {
            jumlah_selesai++;
        }
    }

    float persen_selesai = (total_estimasi > 0)
        ? ((float)total_selesai / (float)total_estimasi) * 100.0f
        : 0.0f;
    float rata_hari = (float)total_sisa_hari / (float)jumlah;
    float estimasi_jam_per_hari = (rata_hari > 0.0f)
        ? ((float)total_sisa_jam / rata_hari)
        : (float)total_sisa_jam;

    printf("\n=== REKAPITULASI KAPASITAS & BEBAN BELAJAR MANDIRI ===\n");
    printf("Total Tugas Tercatat          : %d / %d slot\n", jumlah, MAX_TUGAS);
    printf("Tugas Selesai                 : %d\n", jumlah_selesai);
    printf("Tugas Berstatus KRITIS        : %d\n", jumlah_kritis);
    printf("Total Estimasi Jam Belajar    : %d jam\n", total_estimasi);
    printf("Total Jam Sudah Selesai       : %d jam (%.1f%%)\n", total_selesai, persen_selesai);
    printf("Total Sisa Beban Jam Belajar  : %d jam\n", total_sisa_jam);
    printf("Rata-rata Sisa Hari           : %.1f hari\n", rata_hari);
    printf("Kebutuhan Belajar per Hari    : %.2f jam/hari\n", estimasi_jam_per_hari);
    printf("Rata-rata Skor Prioritas      : %.2f\n", total_skor / (float)jumlah);
}

/* Insertion Sort: mengurutkan dari skor prioritas tertinggi ke terendah */
void urutkan_berdasarkan_skor(TugasBelajar data[], int jumlah) {
    if (jumlah <= 1) {
        printf("\n[Info] Data terlalu sedikit untuk diurutkan.\n");
        return;
    }

    for (int i = 1; i < jumlah; i++) {
        TugasBelajar kunci = data[i];
        int j = i - 1;

        while (j >= 0 && data[j].skor_prioritas < kunci.skor_prioritas) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = kunci;
    }

    printf("\n[Sukses] Data diurutkan berdasarkan skor prioritas (tertinggi ke terendah).\n");
}

/* Insertion Sort: mengurutkan dari ID terkecil ke terbesar untuk Binary Search */
void urutkan_berdasarkan_id(TugasBelajar data[], int jumlah) {
    for (int i = 1; i < jumlah; i++) {
        TugasBelajar kunci = data[i];
        int j = i - 1;

        while (j >= 0 && data[j].id > kunci.id) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = kunci;
    }
}

/* Linear Search berdasarkan Kode Mata Kuliah */
void cari_berdasarkan_kode_mk(const TugasBelajar data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[Info] Data kosong. Tidak ada tugas untuk dicari.\n");
        return;
    }

    char target[MAX_KODE];
    char status[24];
    int ditemukan = 0;

    baca_teks("\nMasukkan Kode Mata Kuliah yang dicari: ", target, sizeof(target));
    for (size_t i = 0; target[i] != '\0'; i++) {
        target[i] = (char)toupper((unsigned char)target[i]);
    }

    printf("\n--- Hasil Pencarian Kode MK '%s' (Linear Search) ---\n", target);
    for (int i = 0; i < jumlah; i++) {
        if (strcmp(data[i].kode_mk, target) == 0) {
            int sisa_jam = data[i].estimasi_jam - data[i].jam_selesai;
            if (sisa_jam < 0) sisa_jam = 0;
            tentukan_status(&data[i], status, sizeof(status));
            printf("ID: %d | Judul: %s | SKS: %d | Sisa Hari: %d | Sisa Jam: %d/%d | Skor: %.2f | Status: %s\n",
                   data[i].id, data[i].judul, data[i].sks,
                   data[i].sisa_hari, sisa_jam, data[i].estimasi_jam,
                   data[i].skor_prioritas, status);
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("Tidak ditemukan tugas dengan kode mata kuliah '%s'.\n", target);
    } else {
        printf("Total ditemukan: %d tugas.\n", ditemukan);
    }
}

/* Binary Search berdasarkan ID pada salinan array terurut ID */
void cari_berdasarkan_id_binary(const TugasBelajar data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[Info] Data kosong. Tidak ada tugas untuk dicari.\n");
        return;
    }

    TugasBelajar salinan[MAX_TUGAS];
    for (int i = 0; i < jumlah; i++) {
        salinan[i] = data[i];
    }
    urutkan_berdasarkan_id(salinan, jumlah);

    int target_id = baca_int_rentang("\nMasukkan ID Tugas yang dicari (1 - 9999): ", 1, 9999);
    int kiri = 0;
    int kanan = jumlah - 1;
    int indeks_ditemukan = -1;

    while (kiri <= kanan) {
        int tengah = kiri + (kanan - kiri) / 2;

        if (salinan[tengah].id == target_id) {
            indeks_ditemukan = tengah;
            break;
        } else if (salinan[tengah].id < target_id) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }

    printf("\n--- Hasil Pencarian ID %d (Binary Search) ---\n", target_id);
    if (indeks_ditemukan != -1) {
        char status[24];
        int sisa_jam = salinan[indeks_ditemukan].estimasi_jam - salinan[indeks_ditemukan].jam_selesai;
        if (sisa_jam < 0) sisa_jam = 0;
        tentukan_status(&salinan[indeks_ditemukan], status, sizeof(status));
        printf("ID: %d | MK: %s | Judul: %s | SKS: %d | Sisa Hari: %d | Sisa Jam: %d/%d | Skor: %.2f | Status: %s\n",
               salinan[indeks_ditemukan].id,
               salinan[indeks_ditemukan].kode_mk,
               salinan[indeks_ditemukan].judul,
               salinan[indeks_ditemukan].sks,
               salinan[indeks_ditemukan].sisa_hari,
               sisa_jam,
               salinan[indeks_ditemukan].estimasi_jam,
               salinan[indeks_ditemukan].skor_prioritas,
               status);
    } else {
        printf("Tugas dengan ID %d tidak ditemukan.\n", target_id);
    }
}

void tampilkan_menu(void) {
    printf("\n===================================================================\n");
    printf("  MANAJEMEN BEBAN BELAJAR MANDIRI & SKORING PRIORITAS DEADLINE\n");
    printf("===================================================================\n");
    printf("1. Tambah tugas & beban belajar mandiri\n");
    printf("2. Tampilkan daftar beban belajar & skor prioritas\n");
    printf("3. Rekapitulasi kapasitas jam belajar mandiri\n");
    printf("4. Urutkan berdasarkan skor prioritas (Insertion Sort)\n");
    printf("5. Cari tugas berdasarkan Kode MK (Linear Search)\n");
    printf("6. Cari tugas berdasarkan ID (Binary Search)\n");
    printf("7. Reset / muat ulang 5 data contoh\n");
    printf("0. Keluar\n");
}