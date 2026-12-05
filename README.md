# Manajemen Beban Belajar Mandiri & Skoring Prioritas Deadline

**Nama:** Syeirhan Rafsyadha Ghaizan  
**NIM:** 2606905  
**Kelas:** Mekatronika dan Kecerdasan Buatan 1B

## 1. Ringkasan Masalah, Calon Pengguna, Solusi, dan Batasan

- **Ringkasan Masalah:** Mahasiswa sering menghadapi berbagai tugas kuliah dan sesi belajar mandiri dengan tenggat waktu, bobot SKS, serta estimasi jam pengerjaan yang berbeda-beda sehingga menyulitkan penentuan prioritas harian dan perkiraan kebutuhan waktu belajar.
- **Calon Pengguna:** Mahasiswa yang mengatur jadwal tugas kuliah dan beban belajar mandiri pada semester berjalan.
- **Solusi:** Aplikasi terminal berbasis bahasa C (`src/main.c`) yang menghitung skor prioritas secara otomatis, menentukan status urgensi tugas, menyajikan rekapitulasi kapasitas jam belajar, serta mendukung pengurutan (*Insertion Sort*) dan pencarian (*Linear Search* dan *Binary Search*).
- **Batasan:** Kapasitas penyimpanan maksimum 20 entri (`MAX_TUGAS = 20`) menggunakan array statis di memori selama sesi program berjalan, serta tanpa menyertakan berkas biner `.exe` ke dalam repositori.

## 2. Daftar Fitur dan Pemetaan Konsep

### A. Daftar Fitur

1. **Tambah Tugas & Beban Belajar (Menu 1):** Menambah data tugas baru (maksimal 20), menampilkan daftar ID terpakai, mencegah duplikasi ID, memvalidasi input, serta menghitung sisa jam dan skor prioritas otomatis.
2. **Tampilkan Daftar Beban Belajar (Menu 2):** Menampilkan daftar tugas lengkap dengan ID, kode MK, judul, SKS, sisa hari, sisa/estimasi jam, skor prioritas, dan status (`SELESAI`, `KRITIS`, `PRIORITAS TINGGI`, `SEDANG`, atau `AMAN`).
3. **Rekapitulasi Kapasitas Jam Belajar (Menu 3):** Menampilkan total tugas tercatat, jumlah tugas selesai dan berstatus `KRITIS`, total estimasi jam, total jam selesai beserta persentasenya, total sisa jam, rata-rata sisa hari, perkiraan kebutuhan jam/hari, dan rata-rata skor prioritas.
4. **Urutkan Berdasarkan Skor Prioritas (Menu 4):** Mengurutkan data dari skor prioritas tertinggi ke terendah menggunakan *Insertion Sort*.
5. **Cari Tugas Berdasarkan Kode MK (Menu 5):** Mencari tugas berdasarkan kode mata kuliah menggunakan *Linear Search*.
6. **Cari Tugas Berdasarkan ID (Menu 6):** Mencari tugas berdasarkan ID menggunakan *Binary Search* pada salinan array lokal yang diurutkan *Insertion Sort* berdasarkan ID, sehingga urutan daftar utama tetap terjaga.
7. **Reset / Muat Ulang Data Contoh (Menu 7):** Memuat ulang 5 data contoh bawaan (`kapasitas: 5/20`).
8. **Keluar (Menu 0):** Mengakhiri program secara normal.

### B. Pemetaan Konsep

| Konsep | Implementasi / Nama | Lokasi Fungsi / Berkas |
|---|---|---|
| **Fungsi** | `main`, `bersihkan_buffer_input`, `baca_int_rentang`, `baca_teks`, `muat_data_contoh`, `hitung_skor_satu_tugas`, `hitung_prioritas_semua`, `tentukan_status`, `cari_indeks_id`, `tampilkan_daftar_id_terpakai`, `tambah_tugas`, `tampilkan_tugas`, `rekap_beban_belajar`, `urutkan_berdasarkan_skor`, `urutkan_berdasarkan_id`, `cari_berdasarkan_kode_mk`, `cari_berdasarkan_id_binary`, `tampilkan_menu` | `src/main.c` |
| **Array of Struct** | `TugasBelajar daftar_tugas[MAX_TUGAS]` (`MAX_TUGAS = 20`) | `src/main.c` |
| **Sorting** | *Insertion Sort* (`urutkan_berdasarkan_skor` & `urutkan_berdasarkan_id`) | `src/main.c` |
| **Searching** | *Linear Search* (`cari_berdasarkan_kode_mk`) & *Binary Search* (`cari_berdasarkan_id_binary`) | `src/main.c` |

## 3. Compiler / Lingkungan Pengujian, Kompilasi, Cara Menjalankan, dan Contoh Penggunaan

- **Compiler / Lingkungan Pengujian:** Compiler C (`gcc`) di lingkungan terminal Windows (`src/main.c`).
- **Perintah Kompilasi:** `gcc src/main.c -o tugas_belajar.exe -Wall -Wextra`
- **Cara Menjalankan:** `.\tugas_belajar.exe`
- **Contoh Penggunaan:** Memuat 5 data contoh awal (`AI200`, `AI201`, `AI202`, `AI204`, `KU100`), memilih menu `6` lalu memasukkan ID `101` untuk menampilkan detail tugas berstatus `KRITIS` via *Binary Search*.

## 4. Tautan Dokumen Repositori & Video Presentasi

- **Usulan Masalah:** https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/usulan-masalah.md
- **Rancangan:** https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/rancangan.md
- **Laporan:** https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/laporan.md
- **Pengujian:** https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/pengujian.md
- **Catatan Proses:** https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/catatan-proses.md
- **Pernyataan Penggunaan AI:** https://github.com/Hiro-eng12/tugas-akhir-alprog-c-Syeirhan-Rafsyadha-Ghaizan/blob/6c7d8934daaeda887d88fdb35876c6f4f866fc6d/docs/penggunaan-ai.md
- **Link Video Presentasi:** [letakkan link presentasi disini]

## 5. Keterbatasan Program dan Sumber Pustaka / Kode

- **Keterbatasan Program:** Aplikasi berjalan di terminal berbasis C tanpa GUI, jaringan/internet, basis data eksternal, penyimpanan permanen ke file eksternal, maupun alarm notifikasi otomatis; data disimpan di memori selama sesi berjalan dengan kapasitas maksimal 20 data.
- **Sumber Pustaka / Kode yang Digunakan:** Pustaka standar C (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`), compiler GCC MinGW saat pengujian terminal, dan pedoman resmi tugas akhir individu mata kuliah Algoritma dan Pemrograman C.