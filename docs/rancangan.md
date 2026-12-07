# Rancangan Program

## 1. Alur Program (Flowchart)

![Flowchart alur program](flowchart-program.png)

Program dimulai dengan memuat data contoh (kapasitas maksimal `MAX_TUGAS = 20`), lalu menampilkan menu utama secara berulang. Pengguna dapat menambah tugas, melihat daftar dan rekap beban belajar, mengurutkan prioritas, mencari data, atau memuat ulang data contoh, hingga memilih keluar untuk mengakhiri program.

## 2. Rancangan Struct

Program menggunakan satu `struct` utama (`TugasBelajar`) di dalam *array* statis berukuran `MAX_TUGAS = 20` karena setiap tugas belajar mandiri memiliki atribut yang saling terikat dalam satu entri: identitas tugas/mata kuliah, bobot SKS, sisa hari menuju tenggat, estimasi dan progres jam belajar, serta skor prioritasnya.

```c
#define MAX_TUGAS 20
#define MIN_CONTOH 5
#define MAX_KODE 16
#define MAX_JUDUL 64

typedef struct {
    int id;                  // unik (1 - 9999)
    char kode_mk[MAX_KODE];  // kode mata kuliah (tidak kosong, dinormalisasi ke huruf kapital)
    char judul[MAX_JUDUL];   // judul tugas / sesi belajar mandiri (tidak kosong)
    int sks;                 // bobot SKS (1 - 6)
    int sisa_hari;           // sisa hari menuju deadline (0 - 60)
    int estimasi_jam;        // estimasi jam belajar mandiri (1 - 100)
    int jam_selesai;         // jam belajar yang sudah selesai (0 - estimasi_jam)
    float skor_prioritas;    // hasil perhitungan skor prioritas tugas
} TugasBelajar;
```

## 3. Logika Pengolahan Data

- **Sisa jam belajar:** dihitung melalui `hitung_sisa_jam` sebagai `max(0, estimasi_jam - jam_selesai)`.
- **Skor prioritas:** dihitung melalui `hitung_skor` dan `hitung_prioritas_semua` dengan faktor deadline (`50.0f` jika `sisa_hari <= 0`, selain itu `100.0f / sisa_hari`) ditambah `(sks * 10.0f)` dan `(sisa_jam * 2.0f)`.
- **Penentuan status urgensi:** ditentukan oleh `tentukan_status` berurutan menjadi `SELESAI` (`sisa_jam == 0`), `KRITIS` (`sisa_hari <= 1` atau `skor_prioritas >= 80.0f`), `PRIORITAS TINGGI` (`sisa_hari <= 3` atau `skor_prioritas >= 55.0f`), `SEDANG` (`skor_prioritas >= 35.0f`), atau `AMAN`.
- **Rekapitulasi beban belajar:** menghitung total tugas tercatat, jumlah tugas selesai dan berstatus `KRITIS`, total estimasi/selesai/sisa jam belajar, persentase progres, rata-rata sisa hari, kebutuhan belajar per hari, serta rata-rata skor prioritas.

## 4. Daftar Fungsi

| No | Nama fungsi | Tanggung jawab |
| :--- | :--- | :--- |
| 1 | `muat_data_contoh()` | Memuat data contoh awal ke dalam *array* tugas dan menghitung skor prioritasnya |
| 2 | `tambah_tugas()` | Memvalidasi kapasitas dan keunikan ID, membaca input tugas baru, menghitung skor, lalu menyimpannya |
| 3 | `tampilkan_tugas()` | Menampilkan tabel daftar tugas beserta sisa/estimasi jam, skor prioritas, dan status urgensi |
| 4 | `rekap_beban_belajar()` | Menghitung dan menampilkan ringkasan kapasitas jam, progres, kebutuhan jam/hari, dan rata-rata skor |
| 5 | `urutkan_berdasarkan_skor()` | Mengurutkan data tugas dari skor prioritas tertinggi ke terendah menggunakan *Insertion Sort* |
| 6 | `urutkan_berdasarkan_id()` | Mengurutkan elemen *array* secara menaik berdasarkan `id` menggunakan *Insertion Sort* |
| 7 | `cari_berdasarkan_kode_mk()` | Mencari tugas berdasarkan kode mata kuliah menggunakan *Linear Search* |
| 8 | `cari_berdasarkan_id_binary()` | Mencari tugas berdasarkan `id` menggunakan *Binary Search* pada salinan *array* terurut ID |
| 9 | `baca_int()` & `baca_teks()` | Memastikan input angka berada pada rentang valid dan input teks tidak kosong atau hanya spasi |
| 10 | `tampilkan_menu()` & `main()` | Menampilkan menu interaktif dan mengatur alur eksekusi hingga pengguna memilih keluar |

## 5. Pilihan Algoritma Sorting dan Searching

- **Sorting:** *Insertion Sort* (`urutkan_berdasarkan_skor` secara menurun berdasarkan `skor_prioritas`, serta `urutkan_berdasarkan_id` secara menaik berdasarkan `id`). Alasan: sederhana diimplementasikan pada *array* berkapasitas kecil (`MAX_TUGAS = 20`) dan efisien untuk data yang sudah mendekati terurut.
- **Searching:** *Linear Search* (`cari_berdasarkan_kode_mk`) untuk pencarian berdasarkan `kode_mk` tanpa mensyaratkan data terurut terlebih dahulu, serta *Binary Search* (`cari_berdasarkan_id_binary`) untuk pencarian berdasarkan `id` setelah data disalin dan diurutkan terlebih dahulu berdasarkan kunci `id` agar urutan daftar utama tetap terjaga.

## 6. Satu Kendala dan Upaya Perbaikan

- **Kendala:** Mengurutkan *array* utama secara langsung untuk keperluan pencarian berdasarkan `id` dapat mengubah urutan prioritas yang sudah ditampilkan atau disusun pengguna.
- **Dugaan penyebab:** Proses *sorting* prasyarat *Binary Search* dijalankan langsung pada *array* utama `daftar_tugas`.
- **Upaya perbaikan:** Menyalin isi *array* ke *array* sementara melalui `salin_dan_urut_id()` lalu menjalankan *Binary Search* di atas salinan tersebut, sehingga susunan data utama tetap aman.