# Manajemen Beban Belajar Mandiri & Skoring Prioritas Deadline

**Nama:** Syeirhan Rafsyadha Ghaizan  
**NIM:** 2606905  
**Kelas:** Mekatronika dan Kecerdasan Buatan 1B

## 1. Ringkasan Masalah, Calon Pengguna, Solusi, dan Batasan

- **Ringkasan Masalah:** Mahasiswa sering menghadapi berbagai tugas kuliah dan sesi belajar mandiri dengan tenggat waktu, bobot SKS, serta estimasi jam pengerjaan yang berbeda-beda sehingga menyulitkan penentuan prioritas harian dan perkiraan kebutuhan waktu belajar.
- **Calon Pengguna:** Mahasiswa yang mengatur jadwal tugas kuliah dan beban belajar mandiri pada semester berjalan.
- **Solusi:** Aplikasi terminal berbasis bahasa C (`src/main.c`) yang menghitung skor prioritas secara otomatis, menentukan status urgensi tugas, menyajikan rekapitulasi kapasitas jam belajar, serta mendukung pengurutan (*Insertion Sort*) dan pencarian (*Linear Search* dan *Binary Search*).
- **Batasan:** Kapasitas penyimpanan maksimum 20 entri (`MAX_TUGAS = 20`) menggunakan array statis di memori selama sesi program berjalan tanpa penyimpanan permanen ke berkas eksternal.

## 2. Daftar Fitur dan Pemetaan Konsep

### A. Daftar Fitur

1. **Tambah Tugas & Beban Belajar (Menu 1):** Menambah data tugas baru (maksimal 20), menampilkan daftar ID terpakai, mencegah duplikasi ID, memvalidasi input, serta menghitung sisa jam dan skor prioritas otomatis.
2. **Tampilkan Daftar Beban Belajar (Menu 2):** Menampilkan daftar tugas lengkap dengan ID, kode MK, judul, SKS, sisa hari, sisa/estimasi jam, skor prioritas, dan status (`SELESAI`, `KRITIS`, `PRIORITAS TINGGI`, `SEDANG`, atau `AMAN`).
3. **Rekapitulasi Kapasitas Jam Belajar (Menu 3):** Menampilkan total tugas tercatat, jumlah tugas selesai dan berstatus `KRITIS`, total estimasi jam, total jam selesai beserta persentasenya, total sisa jam, rata-rata sisa hari, perkiraan kebutuhan jam/hari, dan rata-rata skor prioritas.
4. **Urutkan Berdasarkan Skor Prioritas (Menu 4):** Mengurutkan data dari skor prioritas tertinggi ke terendah menggunakan *Insertion Sort* dan langsung menampilkan hasilnya.
5. **Cari Tugas Berdasarkan Kode MK (Menu 5):** Mencari tugas berdasarkan kode mata kuliah menggunakan *Linear Search*.
6. **Cari Tugas Berdasarkan ID (Menu 6):** Mencari tugas berdasarkan ID menggunakan *Binary Search* pada salinan array lokal yang diurutkan *Insertion Sort* berdasarkan ID, sehingga urutan daftar utama tetap terjaga.
7. **Reset / Muat Ulang Data Contoh (Menu 7):** Memuat ulang 5 data contoh bawaan (`kapasitas: 5/20`).
8. **Keluar (Menu 0):** Mengakhiri program secara normal.

### B. Pemetaan Konsep

| Konsep | Implementasi / Nama | Lokasi Fungsi / Berkas |
|---|---|---|
| **Fungsi** | `main`, `bersihkan_buffer`, `baca_int`, `baca_teks`, `ke_huruf_kapital`, `hitung_sisa_jam`, `hitung_skor`, `hitung_prioritas_semua`, `tentukan_status`, `muat_data_contoh`, `urutkan_berdasarkan_skor`, `urutkan_berdasarkan_id`, `salin_dan_urut_id`, `id_sudah_ada`, `tampilkan_id_terpakai`, `tambah_tugas`, `tampilkan_tugas`, `rekap_beban_belajar`, `cetak_detail_tugas`, `cari_berdasarkan_kode_mk`, `cari_berdasarkan_id_binary`, `tampilkan_menu` | `src/main.c` |
| **Array of Struct** | `TugasBelajar daftar_tugas[MAX_TUGAS]` (`MAX_TUGAS = 20`) | `src/main.c` |
| **Sorting** | *Insertion Sort* (`urutkan_berdasarkan_skor` & `urutkan_berdasarkan_id`) | `src/main.c` |
| **Searching** | *Linear Search* (`cari_berdasarkan_kode_mk`) & *Binary Search* (`cari_berdasarkan_id_binary`) | `src/main.c` |

## 3. Compiler / Lingkungan Pengujian, Kompilasi, Cara Menjalankan, dan Contoh Penggunaan

### Compiler / Lingkungan Pengujian
- **Bahasa Pemrograman:** C
- **Compiler:** GCC (MinGW / GNU Compiler Collection)
- **Lingkungan Pengujian:** Terminal Windows (PowerShell) & Visual Studio Code
- **Berkas Utama:** `src/main.c`

### Perintah Kompilasi
Buka terminal pada folder utama proyek, lalu jalankan perintah berikut:

```powershell
gcc src/main.c -o tugas_belajar.exe -Wall -Wextra

```

### Cara Menjalankan

Setelah proses kompilasi berhasil, jalankan program melalui terminal dengan perintah:

```powershell
.\tugas_belajar.exe

```

### Contoh Penggunaan

```text
[Info] 5 data contoh berhasil dimuat (kapasitas: 5/20).

===================================================================
  MANAJEMEN BEBAN BELAJAR MANDIRI & SKORING PRIORITAS DEADLINE
===================================================================
1. Tambah tugas & beban belajar mandiri
2. Tampilkan daftar beban belajar & skor prioritas
3. Rekapitulasi kapasitas jam belajar mandiri
4. Urutkan berdasarkan skor prioritas (Insertion Sort)
5. Cari tugas berdasarkan Kode MK (Linear Search)
6. Cari tugas berdasarkan ID (Binary Search)
7. Reset / muat ulang 5 data contoh
0. Keluar
Pilih menu (0-7): 6

Masukkan ID Tugas yang dicari (1 - 9999): 101

--- Hasil Pencarian ID 101 (Binary Search) ---
ID: 101 | MK: AI200 | Judul: Implementasi Struct, Sorting, dan Searching | SKS: 4 | Sisa Hari: 2 | Sisa Jam: 8/12 | Skor: 106.00 | Status: KRITIS

```

## 4. Dokumen Proyek & Link Video Presentasi

### Dokumen Proyek

* [Usulan Masalah](https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/usulan-masalah.md)
* [Rancangan Program](https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/rancangan.md)
* [Laporan Tugas Akhir](https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/laporan.md)
* [Hasil Pengujian](https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/pengujian.md)
* [Catatan Proses](https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/catatan-proses.md)
* [Pernyataan Penggunaan AI](https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/penggunaan-ai.md)

### Link Video Presentasi

* [letakkan link presentasi disini]

## 5. Keterbatasan Program dan Sumber Pustaka / Kode

### Keterbatasan Program

* Aplikasi berjalan di terminal berbasis C tanpa antarmuka grafis (GUI), jaringan/internet, basis data eksternal, penyimpanan permanen ke file eksternal, maupun alarm notifikasi otomatis.
* Data disimpan sementara di memori (`array of struct` dengan kapasitas maksimal `20` data / `MAX_TUGAS = 20`) selama sesi program berjalan dan tidak tersimpan permanen setelah program ditutup.

### Sumber Pustaka / Kode yang Digunakan

* `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<ctype.h>` (Pustaka standar bahasa C untuk input/output, utilitas memori/konversi, manipulasi string, dan pengecekan karakter).
* *Compiler* GCC (MinGW) yang digunakan saat kompilasi dan pengujian di terminal.
* Pedoman resmi tugas akhir individu mata kuliah Algoritma dan Pemrograman C.
