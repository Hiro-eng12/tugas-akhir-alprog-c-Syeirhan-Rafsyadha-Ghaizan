```markdown
# Rancangan Program

## 1. Alur Program (Flowchart)

![Flowchart alur program](flowchart-program.png)

Program berjalan berulang menampilkan menu utama (0–6) untuk mengelola data tugas belajar, menghitung skor prioritas, mengurutkan, dan mencari data. Pengguna dapat menjalankan fitur sesuai pilihan hingga memilih menu keluar (`0`) untuk mengakhiri program. Data disimpan di memori selama sesi berjalan tanpa penyimpanan ke file eksternal.

## 2. Rancangan Struct

Program memakai satu struct utama (`TugasBelajar`) dalam array statis berukuran `MAX_TUGAS = 20` (dengan konstanta pendukung `MIN_CONTOH = 5`, `MAX_KODE = 16`, dan `MAX_JUDUL = 64`) karena setiap entri tugas menyimpan beberapa atribut bertipe berbeda (`int`, `char[]`, dan `float`) untuk mencatat identitas, jadwal, beban belajar, serta skor prioritas.

```c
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

TugasBelajar daftar_tugas[MAX_TUGAS];
int jumlah_tugas = 0;

```

## 3. Logika Pengolahan Data

* **Sisa jam:** dihitung dengan `hitung_sisa_jam` menggunakan rumus `max(0, estimasi_jam - jam_selesai)`.
* **Faktor deadline:** bernilai `50.0f` jika `sisa_hari <= 0`, dan `100.0f / sisa_hari` jika `sisa_hari > 0`.
* **Skor prioritas:** dihitung melalui `hitung_skor` dan `hitung_prioritas_semua` dengan rumus `Faktor Deadline + (sks * 10.0f) + (sisa_jam * 2.0f)`.
* **Penentuan status:** ditentukan oleh `tentukan_status` secara berurutan: `SELESAI` (`sisa_jam == 0`), `KRITIS` (`sisa_hari <= 1` atau `skor_prioritas >= 80.0f`), `PRIORITAS TINGGI` (`sisa_hari <= 3` atau `skor_prioritas >= 55.0f`), `SEDANG` (`skor_prioritas >= 35.0f`), dan `AMAN` untuk kondisi lainnya.
* **Rekap beban belajar:** merangkum total tugas, beban jam belajar, serta distribusi status/prioritas tugas yang sedang berjalan.

## 4. Daftar Fungsi

| No | Nama fungsi | Tanggung jawab |
| --- | --- | --- |
| 1 | `tampilkan_menu()` | Menampilkan daftar menu utama (0–6) kepada pengguna |
| 2 | `tambah_tugas()` | Menambah data tugas belajar baru ke dalam array jika kapasitas belum penuh |
| 3 | `tampilkan_tugas()` | Menampilkan seluruh daftar tugas beserta informasi dan statusnya |
| 4 | `rekap_beban_belajar()` | Menghitung dan menampilkan rekapitulasi beban belajar serta prioritas tugas |
| 5 | `urutkan_berdasarkan_skor()` | Mengurutkan tugas secara menurun berdasarkan `skor_prioritas` menggunakan Insertion Sort |
| 6 | `urutkan_berdasarkan_id()` | Mengurutkan salinan array tugas secara menaik berdasarkan `id` menggunakan Insertion Sort |
| 7 | `cari_berdasarkan_kode_mk()` | Mencari tugas berdasarkan `kode_mk` menggunakan Linear Search |
| 8 | `cari_berdasarkan_id_binary()` | Mencari tugas berdasarkan `id` menggunakan Binary Search pada salinan array yang sudah terurut ID |
| 9 | `hitung_skor()` / `hitung_prioritas_semua()` | Menghitung nilai `skor_prioritas` satu tugas atau seluruh data tugas |
| 10 | `tentukan_status()` | Menentukan label status urgensi tugas berdasarkan sisa jam, sisa hari, dan skor prioritas |
| 11 | `muat_data_contoh()` | Memuat data contoh awal ke dalam array tugas |
| 12 | `bersihkan_buffer()`, `baca_int()`, `baca_teks()`, `ke_huruf_kapital()`, `hitung_sisa_jam()`, `id_sudah_ada()`, `tampilkan_id_terpakai()`, `salin_dan_urut_id()`, `cetak_detail_tugas()` | Fungsi bantu untuk validasi input, manipulasi teks/array, dan pencetakan detail |

## 5. Pilihan Algoritma Sorting dan Searching

* **Sorting:** Insertion Sort, berdasarkan `skor_prioritas` (menurun pada daftar utama) dan `id` (menaik pada salinan array). Alasan: sederhana diimplementasikan pada array berukuran kecil (`MAX_TUGAS = 20`) dan efisien untuk data yang relatif kecil atau hampir terurut.
* **Searching:** Linear Search berdasarkan `kode_mk` dan Binary Search berdasarkan `id`. Alasan: Linear Search cocok untuk pencarian berdasarkan `kode_mk` tanpa mengubah urutan daftar utama, sedangkan Binary Search mempercepat pencarian berdasarkan `id` pada salinan array yang sudah diurutkan berdasarkan `id`.

## 6. Kendala dan Upaya Perbaikan

* **Kendala:** Mengurutkan array utama secara langsung berdasarkan `id` demi keperluan Binary Search dapat mengubah urutan tampilan atau urutan prioritas yang sedang dipakai pengguna.
* **Upaya perbaikan:** Membuat fungsi `salin_dan_urut_id()` agar proses pengurutan berdasarkan `id` dilakukan pada array salinan, sehingga urutan array utama tetap aman.