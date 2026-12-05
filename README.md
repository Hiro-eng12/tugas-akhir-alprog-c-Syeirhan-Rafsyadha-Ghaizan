# Manajemen Beban Belajar Mandiri & Skoring Prioritas Deadline

- **Nama:** Syeirhan Rafsyadha Ghaizan
- **NIM:** 2606905
- **Kelas:** Mekatronika Dan Kecerdasan Buatan 1B

## Ringkasan Masalah, Calon Pengguna, Solusi, dan Batasan
- **Ringkasan Masalah:** Mahasiswa sering menghadapi berbagai tugas kuliah dan sesi belajar mandiri dengan tenggat waktu, bobot SKS, dan estimasi jam pengerjaan yang berbeda-beda sehingga menyulitkan penentuan prioritas harian serta perkiraan kebutuhan waktu belajar.
- **Calon Pengguna:** Mahasiswa yang mengatur jadwal tugas kuliah dan beban belajar mandiri pada semester berjalan.
- **Solusi:** Aplikasi terminal berbahasa C (`src/main.c`) yang menghitung skor prioritas secara otomatis, menentukan status urgensi tugas, menyajikan rekapitulasi kapasitas jam belajar, serta mendukung pengurutan (*Insertion Sort*) dan pencarian (*Linear Search* & *Binary Search*).
- **Batasan:** Kapasitas penyimpanan maksimum `20` entri (`MAX_TUGAS = 20`) pada array statis di memori selama sesi program berjalan, serta tanpa menyertakan berkas biner `.exe` ke dalam repositori.

## Daftar Fitur dan Pemetaan Konsep
- **Tambah Tugas & Beban Belajar (`Menu 1`):** menambahkan data tugas baru (maksimal `20`), menampilkan daftar ID yang sedang terpakai, mencegah duplikasi ID, memvalidasi input, serta menghitung sisa jam dan skor prioritas otomatis.
- **Tampilkan Daftar Beban Belajar (`Menu 2`):** menampilkan daftar tugas lengkap dengan ID, kode mata kuliah, judul, SKS, sisa hari, sisa/estimasi jam, skor prioritas, dan status (`SELESAI`, `KRITIS`, `PRIORITAS TINGGI`, `SEDANG`, atau `AMAN`).
- **Rekapitulasi Kapasitas Jam Belajar (`Menu 3`):** menampilkan total tugas tercatat, jumlah tugas selesai dan berstatus `KRITIS`, total estimasi jam, total jam selesai beserta persentasenya, total sisa jam, rata-rata sisa hari, perkiraan kebutuhan jam/hari, dan rata-rata skor prioritas.
- **Urutkan Berdasarkan Skor Prioritas (`Menu 4`):** mengurutkan data dari skor prioritas tertinggi ke terendah menggunakan *Insertion Sort*.
- **Cari Tugas Berdasarkan Kode MK (`Menu 5`):** mencari tugas berdasarkan kode mata kuliah menggunakan *Linear Search*.
- **Cari Tugas Berdasarkan ID (`Menu 6`):** mencari tugas berdasarkan ID menggunakan *Binary Search* pada salinan array lokal yang diurutkan *Insertion Sort* berdasarkan ID, sehingga urutan daftar utama tetap terjaga.
- **Reset / Muat Ulang Data Contoh (`Menu 7`):** memuat ulang `5` data contoh bawaan (`kapasitas: 5/20`).
- **Keluar (`Menu 0`):** mengakhiri program secara normal.

### Pemetaan Konsep
| Konsep | Implementasi / Nama | Lokasi Fungsi / Berkas |
| :--- | :--- | :--- |
| **Fungsi** | `main`, `bersihkan_buffer_input`, `baca_int_rentang`, `baca_teks`, `muat_data_contoh`, `hitung_skor_satu_tugas`, `hitung_prioritas_semua`, `tentukan_status`, `cari_indeks_id`, `tampilkan_daftar_id_terpakai`, `tambah_tugas`, `tampilkan_tugas`, `rekap_beban_belajar`, `urutkan_berdasarkan_skor`, `urutkan_berdasarkan_id`, `cari_berdasarkan_kode_mk`, `cari_berdasarkan_id_binary`, `tampilkan_menu` | `src/main.c` |
| **Array of Struct** | `TugasBelajar daftar_tugas[MAX_TUGAS]` (`MAX_TUGAS = 20`) | `src/main.c` |
| **Sorting** | *Insertion Sort* (`urutkan_berdasarkan_skor` & `urutkan_berdasarkan_id`) | `src/main.c` |
| **Searching** | *Linear Search* (`cari_berdasarkan_kode_mk`) & *Binary Search* (`cari_berdasarkan_id_binary`) | `src/main.c` |

## Compiler / Lingkungan Pengujian, Kompilasi, Cara Menjalankan & Contoh Penggunaan
- **Compiler / Lingkungan Pengujian:** Compiler C (`gcc`) di lingkungan terminal Windows.
- **Perintah Kompilasi:**
  ```powershell
  gcc src/main.c -o tugas_belajar.exe -Wall -Wextra