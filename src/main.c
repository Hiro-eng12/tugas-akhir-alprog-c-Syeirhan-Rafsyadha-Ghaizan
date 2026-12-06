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

/* Utilitas input & helper */
void bersihkan_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int baca_int(const char *label, int min_val, int max_val) {
    int nilai;
    while (1) {
        printf("%s", label);
        if (scanf("%d", &nilai) != 1) {
            bersihkan_buffer();
            printf("Input harus berupa angka bulat. Coba lagi.\n");
        } else if (nilai < min_val || nilai > max_val) {
            bersihkan_buffer();
            printf("Nilai harus berada pada rentang %d sampai %d. Coba lagi.\n", min_val, max_val);
        } else {
            bersihkan_buffer();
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

        int ada_huruf = 0;
        for (size_t i = 0; out[i] != '\0'; i++) {
            if (!isspace((unsigned char)out[i])) {
                ada_huruf = 1;
                break;
            }
        }
        if (out[0] != '\0' && ada_huruf) return;
        printf("Input tidak boleh kosong atau hanya spasi. Coba lagi.\n");
    }
}

void ke_huruf_kapital(char *teks) {
    for (size_t i = 0; teks[i] != '\0'; i++) {
        teks[i] = (char)toupper((unsigned char)teks[i]);
    }
}

int hitung_sisa_jam(const TugasBelajar *t) {
    int sisa = t->estimasi_jam - t->jam_selesai;
    return (sisa < 0) ? 0 : sisa;
}

/* Skoring, status & data awal */
static float hitung_skor(const TugasBelajar *t) {
    float faktor_deadline = (t->sisa_hari <= 0) ? 50.0f : (100.0f / (float)t->sisa_hari);
    return faktor_deadline + ((float)t->sks * 10.0f) + ((float)hitung_sisa_jam(t) * 2.0f);
}

void hitung_prioritas_semua(TugasBelajar data[], int jumlah) {
    for (int i = 0; i < jumlah; i++) {
        data[i].skor_prioritas = hitung_skor(&data[i]);
    }
}

void tentukan_status(const TugasBelajar *t, char *out, size_t ukuran) {
    if (hitung_sisa_jam(t) == 0) {
        snprintf(out, ukuran, "SELESAI");
    } else if (t->sisa_hari <= 1 || t->skor_prioritas >= 80.0f) {
        snprintf(out, ukuran, "KRITIS");
    } else if (t->sisa_hari <= 3 || t->skor_prioritas >= 55.0f) {
        snprintf(out, ukuran, "PRIORITAS TINGGI");
    } else if (t->skor_prioritas >= 35.0f) {
        snprintf(out, ukuran, "SEDANG");
    } else {
        snprintf(out, ukuran, "AMAN");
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
        data[(*jumlah)++] = contoh[i];
    }
    hitung_prioritas_semua(data, *jumlah);
    printf("\n[Info] %d data contoh berhasil dimuat (kapasitas: %d/%d).\n",
           *jumlah, *jumlah, MAX_TUGAS);
}

/* Sorting (Insertion Sort) & helper salinan ID */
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

int salin_dan_urut_id(const TugasBelajar src[], TugasBelajar dst[], int jumlah) {
    for (int i = 0; i < jumlah; i++) dst[i] = src[i];
    urutkan_berdasarkan_id(dst, jumlah);
    return jumlah;
}

int id_sudah_ada(const TugasBelajar data[], int jumlah, int id) {
    for (int i = 0; i < jumlah; i++) {
        if (data[i].id == id) return 1;
    }
    return 0;
}

void tampilkan_id_terpakai(const TugasBelajar data[], int jumlah) {
    printf("ID terpakai saat ini          : ");
    if (jumlah == 0) {
        printf("(belum ada)\n");
        return;
    }
    TugasBelajar salinan[MAX_TUGAS];
    salin_dan_urut_id(data, salinan, jumlah);
    for (int i = 0; i < jumlah; i++) {
        printf("%d%s", salinan[i].id, (i < jumlah - 1) ? ", " : "\n");
    }
}

/* Fitur utama */
void tambah_tugas(TugasBelajar data[], int *jumlah) {
    if (*jumlah >= MAX_TUGAS) {
        printf("\n[Peringatan] Kapasitas penuh (%d/%d data). Tidak bisa menambah tugas baru.\n",
               *jumlah, MAX_TUGAS);
        return;
    }

    TugasBelajar baru;
    printf("\n--- Tambah Data Tugas & Beban Belajar Mandiri ---\n");
    tampilkan_id_terpakai(data, *jumlah);

    while (1) {
        baru.id = baca_int("ID Tugas (1 - 9999): ", 1, 9999);
        if (!id_sudah_ada(data, *jumlah, baru.id)) break;
        printf("ID %d sudah digunakan. Masukkan ID lain.\n", baru.id);
    }

    baca_teks("Kode Mata Kuliah (maks 15 karakter): ", baru.kode_mk, sizeof(baru.kode_mk));
    ke_huruf_kapital(baru.kode_mk);
    baca_teks("Judul Tugas / Sesi Belajar Mandiri: ", baru.judul, sizeof(baru.judul));

    baru.sks = baca_int("Bobot SKS (1 - 6): ", 1, 6);
    baru.sisa_hari = baca_int("Sisa Hari Menuju Deadline (0 - 60): ", 0, 60);
    baru.estimasi_jam = baca_int("Estimasi Jam Belajar Mandiri (1 - 100): ", 1, 100);
    baru.jam_selesai = baca_int("Jam Belajar Sudah Selesai (0 - estimasi): ", 0, baru.estimasi_jam);
    baru.skor_prioritas = hitung_skor(&baru);

    data[(*jumlah)++] = baru;
    printf("[Sukses] Tugas '%s' ditambahkan (Skor Prioritas: %.2f).\n",
           baru.judul, baru.skor_prioritas);
}

void tampilkan_tugas(const TugasBelajar data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[Info] Belum ada data tugas tersimpan.\n");
        return;
    }

    char status[24];
    printf("\n=== DAFTAR BEBAN BELAJAR MANDIRI & SKOR PRIORITAS (%d/%d) ===\n", jumlah, MAX_TUGAS);
    printf("%-4s | %-7s | %-32s | %-3s | %-4s | %-11s | %-6s | %-16s\n",
           "ID", "MK", "JUDUL TUGAS", "SKS", "HARI", "SISA/EST JAM", "SKOR", "STATUS");
    printf("--------------------------------------------------------------------------------------------------------\n");

    for (int i = 0; i < jumlah; i++) {
        tentukan_status(&data[i], status, sizeof(status));
        printf("%-4d | %-7s | %-32.32s | %-3d | %-4d | %3d/%-4d jam | %6.2f | %-16s\n",
               data[i].id, data[i].kode_mk, data[i].judul, data[i].sks,
               data[i].sisa_hari, hitung_sisa_jam(&data[i]), data[i].estimasi_jam,
               data[i].skor_prioritas, status);
    }
}

void rekap_beban_belajar(const TugasBelajar data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[Info] Belum ada data untuk direkap.\n");
        return;
    }

    int tot_est = 0, tot_sel = 0, tot_sisa = 0, tot_hari = 0, n_kritis = 0, n_selesai = 0;
    float tot_skor = 0.0f;
    char status[24];

    for (int i = 0; i < jumlah; i++) {
        tot_est += data[i].estimasi_jam;
        tot_sel += data[i].jam_selesai;
        tot_sisa += hitung_sisa_jam(&data[i]);
        tot_hari += data[i].sisa_hari;
        tot_skor += data[i].skor_prioritas;

        tentukan_status(&data[i], status, sizeof(status));
        if (strcmp(status, "KRITIS") == 0) n_kritis++;
        else if (strcmp(status, "SELESAI") == 0) n_selesai++;
    }

    float persen = (tot_est > 0) ? ((float)tot_sel / (float)tot_est) * 100.0f : 0.0f;
    float rata_hari = (float)tot_hari / (float)jumlah;
    float jam_per_hari = (rata_hari > 0.0f) ? ((float)tot_sisa / rata_hari) : (float)tot_sisa;

    printf("\n=== REKAPITULASI KAPASITAS & BEBAN BELAJAR MANDIRI ===\n");
    printf("Total Tugas Tercatat          : %d / %d slot\n", jumlah, MAX_TUGAS);
    printf("Tugas Selesai                 : %d\n", n_selesai);
    printf("Tugas Berstatus KRITIS        : %d\n", n_kritis);
    printf("Total Estimasi Jam Belajar    : %d jam\n", tot_est);
    printf("Total Jam Sudah Selesai       : %d jam (%.1f%%)\n", tot_sel, persen);
    printf("Total Sisa Beban Jam Belajar  : %d jam\n", tot_sisa);
    printf("Rata-rata Sisa Hari           : %.1f hari\n", rata_hari);
    printf("Kebutuhan Belajar per Hari    : %.2f jam/hari\n", jam_per_hari);
    printf("Rata-rata Skor Prioritas      : %.2f\n", tot_skor / (float)jumlah);
}

void cetak_detail_tugas(const TugasBelajar *t, int sertakan_mk) {
    char status[24];
    tentukan_status(t, status, sizeof(status));
    if (sertakan_mk) {
        printf("ID: %d | MK: %s | Judul: %s | SKS: %d | Sisa Hari: %d | Sisa Jam: %d/%d | Skor: %.2f | Status: %s\n",
               t->id, t->kode_mk, t->judul, t->sks, t->sisa_hari,
               hitung_sisa_jam(t), t->estimasi_jam, t->skor_prioritas, status);
    } else {
        printf("ID: %d | Judul: %s | SKS: %d | Sisa Hari: %d | Sisa Jam: %d/%d | Skor: %.2f | Status: %s\n",
               t->id, t->judul, t->sks, t->sisa_hari,
               hitung_sisa_jam(t), t->estimasi_jam, t->skor_prioritas, status);
    }
}

/* Linear Search berdasarkan Kode MK */
void cari_berdasarkan_kode_mk(const TugasBelajar data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[Info] Data kosong. Tidak ada tugas untuk dicari.\n");
        return;
    }

    char target[MAX_KODE];
    int ditemukan = 0;
    baca_teks("\nMasukkan Kode Mata Kuliah yang dicari: ", target, sizeof(target));
    ke_huruf_kapital(target);

    printf("\n--- Hasil Pencarian Kode MK '%s' (Linear Search) ---\n", target);
    for (int i = 0; i < jumlah; i++) {
        if (strcmp(data[i].kode_mk, target) == 0) {
            cetak_detail_tugas(&data[i], 0);
            ditemukan++;
        }
    }
    if (ditemukan == 0) printf("Tidak ditemukan tugas dengan kode mata kuliah '%s'.\n", target);
    else printf("Total ditemukan: %d tugas.\n", ditemukan);
}

/* Binary Search berdasarkan ID pada salinan terurut ID */
void cari_berdasarkan_id_binary(const TugasBelajar data[], int jumlah) {
    if (jumlah == 0) {
        printf("\n[Info] Data kosong. Tidak ada tugas untuk dicari.\n");
        return;
    }

    TugasBelajar salinan[MAX_TUGAS];
    salin_dan_urut_id(data, salinan, jumlah);

    int target_id = baca_int("\nMasukkan ID Tugas yang dicari (1 - 9999): ", 1, 9999);
    int kiri = 0, kanan = jumlah - 1, idx = -1;

    while (kiri <= kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        if (salinan[tengah].id == target_id) {
            idx = tengah;
            break;
        } else if (salinan[tengah].id < target_id) {
            kiri = tengah + 1;
        } else {
            kanan = tengah - 1;
        }
    }

    printf("\n--- Hasil Pencarian ID %d (Binary Search) ---\n", target_id);
    if (idx != -1) cetak_detail_tugas(&salinan[idx], 1);
    else printf("Tugas dengan ID %d tidak ditemukan.\n", target_id);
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

int main(void) {
    TugasBelajar daftar_tugas[MAX_TUGAS];
    int jumlah_tugas = 0, pilihan;

    muat_data_contoh(daftar_tugas, &jumlah_tugas);

    do {
        tampilkan_menu();
        pilihan = baca_int("Pilih menu (0-7): ", 0, 7);

        switch (pilihan) {
            case 1: tambah_tugas(daftar_tugas, &jumlah_tugas); break;
            case 2: tampilkan_tugas(daftar_tugas, jumlah_tugas); break;
            case 3: rekap_beban_belajar(daftar_tugas, jumlah_tugas); break;
            case 4:
                urutkan_berdasarkan_skor(daftar_tugas, jumlah_tugas);
                tampilkan_tugas(daftar_tugas, jumlah_tugas);
                break;
            case 5: cari_berdasarkan_kode_mk(daftar_tugas, jumlah_tugas); break;
            case 6: cari_berdasarkan_id_binary(daftar_tugas, jumlah_tugas); break;
            case 7: muat_data_contoh(daftar_tugas, &jumlah_tugas); break;
            case 0: printf("\nProgram selesai. Semangat mengatur beban belajar mandirimu!\n"); break;
            default: printf("\nPilihan tidak valid.\n"); break;
        }
    } while (pilihan != 0);

    return 0;
}
tets;