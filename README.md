# Manajemen Beban Belajar Mandiri & Skoring Prioritas Deadline

**Nama:** Syeirhan Rafsyadha Ghaizan  
**NIM:** 2606905  
**Kelas:** Mekatronika dan Kecerdasan Buatan 1B

## 1. Ringkasan Masalah, Calon Pengguna, Solusi, dan Batasan

- **Ringkasan Masalah:** Mahasiswa sering menghadapi berbagai tugas kuliah dan sesi belajar mandiri dengan tenggat waktu, bobot SKS, serta estimasi jam pengerjaan yang berbeda-beda. Kondisi tersebut menyulitkan mahasiswa dalam menentukan prioritas harian dan memperkirakan kebutuhan waktu belajar.
- **Calon Pengguna:** Mahasiswa yang mengatur jadwal tugas kuliah dan beban belajar mandiri pada semester berjalan.
- **Solusi:** Aplikasi terminal berbasis bahasa C (`src/main.c`) yang menghitung skor prioritas secara otomatis, menentukan status urgensi tugas, menyajikan rekapitulasi kapasitas jam belajar, serta mendukung pengurutan (*Insertion Sort*) dan pencarian (*Linear Search* dan *Binary Search*).
- **Batasan:** Program memiliki kapasitas penyimpanan maksimum 20 entri (`MAX_TUGAS = 20`) menggunakan array statis di memori selama sesi program berjalan. Program juga tidak menyertakan berkas biner `.exe` ke dalam repositori.

## 2. Daftar Fitur dan Pemetaan Konsep

### A. Daftar Fitur

1. **Tambah Tugas & Beban Belajar (Menu 1)**  
   Menambahkan data tugas baru dengan kapasitas maksimal 20 data, menampilkan daftar ID yang sedang terpakai, mencegah duplikasi ID, memvalidasi input, serta menghitung sisa jam dan skor prioritas secara otomatis.

2. **Tampilkan Daftar Beban Belajar (Menu 2)**  
   Menampilkan daftar tugas lengkap dengan ID, kode mata kuliah, judul, SKS, sisa hari, sisa/estimasi jam, skor prioritas, dan status (`SELESAI`, `KRITIS`, `PRIORITAS TINGGI`, `SEDANG`, atau `AMAN`).

3. **Rekapitulasi Kapasitas Jam Belajar (Menu 3)**  
   Menampilkan total tugas tercatat, jumlah tugas selesai dan berstatus `KRITIS`, total estimasi jam, total jam selesai beserta persentasenya, total sisa jam, rata-rata sisa hari, perkiraan kebutuhan jam/hari, serta rata-rata skor prioritas.

4. **Urutkan Berdasarkan Skor Prioritas (Menu 4)**  
   Mengurutkan data berdasarkan skor prioritas dari tertinggi ke terendah menggunakan algoritma *Insertion Sort*.

5. **Cari Tugas Berdasarkan Kode MK (Menu 5)**  
   Mencari data tugas berdasarkan kode mata kuliah menggunakan algoritma *Linear Search*.

6. **Cari Tugas Berdasarkan ID (Menu 6)**  
   Mencari data tugas berdasarkan ID menggunakan algoritma *Binary Search* pada salinan array lokal yang telah diurutkan menggunakan *Insertion Sort* berdasarkan ID, sehingga urutan daftar utama tetap terjaga.

7. **Reset / Muat Ulang Data Contoh (Menu 7)**  
   Memuat ulang 5 data contoh bawaan dengan kapasitas awal `5/20`.

8. **Keluar (Menu 0)**  
   Mengakhiri program secara normal.

### B. Pemetaan Konsep

| Konsep | Implementasi / Nama | Lokasi Fungsi / Berkas |
|---|---|---|
| **Fungsi** | `main`, `bersihkan_buffer_input`, `baca_int_rentang`, `baca_teks`, `muat_data_contoh`, `hitung_skor_satu_tugas`, `hitung_prioritas_semua`, `tentukan_status`, `cari_indeks_id`, `tampilkan_daftar_id_terpakai`, `tambah_tugas`, `tampilkan_tugas`, `rekap_beban_belajar`, `urutkan_berdasarkan_skor`, `urutkan_berdasarkan_id`, `cari_berdasarkan_kode_mk`, `cari_berdasarkan_id_binary`, `tampilkan_menu` | `src/main.c` |
| **Array of Struct** | `TugasBelajar daftar_tugas[MAX_TUGAS]` dengan `MAX_TUGAS = 20` | `src/main.c` |
| **Sorting** | *Insertion Sort* melalui fungsi `urutkan_berdasarkan_skor` dan `urutkan_berdasarkan_id` | `src/main.c` |
| **Searching** | *Linear Search* melalui `cari_berdasarkan_kode_mk` dan *Binary Search* melalui `cari_berdasarkan_id_binary` | `src/main.c` |

## 3. Compiler / Lingkungan Pengujian, Kompilasi, Cara Menjalankan, dan Contoh Penggunaan

### A. Compiler / Lingkungan Pengujian

- **Bahasa Pemrograman:** C.
- **Compiler:** GCC (GNU Compiler Collection).
- **Lingkungan Pengujian:** Terminal Windows.
- **Berkas Utama:** `src/main.c`.

### B. Perintah Kompilasi
```powershell
  gcc src/main.c -o tugas_belajar.exe -Wall -Wextra

## Tautan Dokumen Repositori & Video Presentasi
- **Usulan Masalah:** [Isi tautan file `docs/usulan-masalah.md` di repo]
- **Rancangan:** [Isi tautan file `docs/rancangan.md` di repo]
- **Laporan:** [Isi tautan file `docs/laporan.md` di repo]
- **Pengujian:** [Isi tautan file `docs/pengujian.md` di repo]
- **Catatan Proses:** [Isi tautan file `docs/catatan-proses.md` di repo]
- **Pernyataan Penggunaan AI:** [Isi tautan file `docs/penggunaan-ai.md` di repo]
- **Link Video Presentasi:** [letakkan link presentasi disini]

## Keterbatasan Program dan Sumber Pustaka / Kode
- **Keterbatasan Program:**
  - Aplikasi berjalan di terminal berbasis C tanpa antarmuka grafis (GUI), jaringan/internet, basis data eksternal, maupun fitur penyimpanan permanen ke file eksternal.
  - Data disimpan dalam memori selama sesi program berjalan (`array of struct` dengan kapasitas maksimal `20` data) dan tidak mengatur alarm notifikasi otomatis.
- **Sumber Pustaka / Kode yang Digunakan:**
  - Dokumentasi standar bahasa C (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`) dan *compiler* GCC MinGW yang digunakan saat pengujian di terminal.
  - Pedoman resmi tugas akhir individu mata kuliah Algoritma dan Pemrograman C.