# Rancangan Sistem: Manajemen Beban Belajar Mandiri & Skoring Prioritas Deadline

## 1. Struktur Data Utama (`array of struct`)
Data beban belajar mandiri disimpan menggunakan array statis bertipe `TugasBelajar` dengan kapasitas maksimum `MAX_TUGAS = 20`:

```c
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