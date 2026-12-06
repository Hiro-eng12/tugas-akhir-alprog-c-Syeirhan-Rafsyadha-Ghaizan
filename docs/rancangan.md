# Rancangan Sistem: Manajemen Beban Belajar Mandiri & Skoring Prioritas Deadline

## 1. Struktur Data Utama (`array of struct`)
Program menggunakan struktur data `TugasBelajar` dalam *array* statis berukuran `MAX_TUGAS = 20` (dengan konstanta pendukung `MIN_CONTOH = 5`, `MAX_KODE = 16`, dan `MAX_JUDUL = 64`) karena setiap entri tugas membutuhkan beberapa atribut dengan tipe data berbeda (`int`, `char[]`, dan `float`) untuk mencatat identitas, jadwal/beban belajar, serta nilai prioritasnya:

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

```

Data disimpan di memori selama sesi program berjalan tanpa penyimpanan permanen ke file eksternal.

## 2. Perhitungan Skor Prioritas & Penentuan Status

Setiap tugas dihitung nilai `skor_prioritas` melalui `hitung_skor` dan `hitung_prioritas_semua`:

* **Sisa Jam:** `max(0, estimasi_jam - jam_selesai)` melalui `hitung_sisa_jam`.
* **Faktor Deadline:** `50.0f` jika `sisa_hari <= 0`, selain itu `100.0f / sisa_hari`.
* **Skor Prioritas:** `Faktor Deadline + (sks * 10.0f) + (sisa_jam * 2.0f)`.

Status urgensi ditentukan oleh `tentukan_status` dengan urutan pengecekan:

1. `SELESAI`: jika `sisa_jam == 0`.
2. `KRITIS`: jika `sisa_hari <= 1` atau `skor_prioritas >= 80.0f`.
3. `PRIORITAS TINGGI`: jika `sisa_hari <= 3` atau `skor_prioritas >= 55.0f`.
4. `SEDANG`: jika `skor_prioritas >= 35.0f`.
5. `AMAN`: untuk kondisi di bawah ambang tersebut.

## 3. Modularisasi Fungsi Utama

Program dipecah menjadi beberapa fungsi agar mudah dibaca, dipelihara, dan diuji:

* **Input & helper:** `bersihkan_buffer`, `baca_int`, `baca_teks`, `ke_huruf_kapital`, `hitung_sisa_jam`, `id_sudah_ada`, `tampilkan_id_terpakai`, `salin_dan_urut_id`, `cetak_detail_tugas`.
* **Skoring, status & data contoh:** `hitung_skor`, `hitung_prioritas_semua`, `tentukan_status`, `muat_data_contoh`.
* **Sorting & searching:** `urutkan_berdasarkan_skor` (*Insertion Sort* menurun berdasarkan skor prioritas), `urutkan_berdasarkan_id` (*Insertion Sort* menaik berdasarkan ID pada salinan array), `cari_berdasarkan_kode_mk` (*Linear Search*), dan `cari_berdasarkan_id_binary` (*Binary Search*).
* **Alur utama:** `tampilkan_menu`, `tambah_tugas`, `tampilkan_tugas`, `rekap_beban_belajar`, dan `main`.

## 4. Flowchart Program

Diagram alir perancangan program disimpan pada berkas `docs/flowchart-program.png`: https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/c27d4bb9d02d80fada1a8e959e0a6c5672a4e386/docs/flowchart-program.png
