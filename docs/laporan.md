# Laporan Akhir Proyek: Manajemen Beban Belajar Mandiri & Skoring Prioritas Deadline

## 1. Ringkasan Masalah dan Solusi
Mahasiswa sering menghadapi beberapa tugas kuliah dan sesi belajar mandiri dengan tenggat waktu, bobot SKS, dan estimasi jam pengerjaan yang berbeda-beda tanpa urutan prioritas yang terukur. Kondisi ini menyulitkan penentuan tugas mana yang harus dikerjakan terlebih dahulu serta memperkirakan kebutuhan waktu belajar per hari.

Untuk menjawab kebutuhan tersebut, dibangun aplikasi terminal berbahasa C (`src/main.c`) yang mengelola data beban belajar mandiri hingga maksimal `20` entri (`MAX_TUGAS = 20`) menggunakan `array of struct` (`TugasBelajar`) di memori selama sesi program berjalan tanpa penyimpanan permanen ke file eksternal. Program menghitung skor prioritas otomatis berdasarkan faktor sisa hari tenggat, bobot SKS, dan sisa jam belajar, menentukan status tugas (`SELESAI`, `KRITIS`, `PRIORITAS TINGGI`, `SEDANG`, atau `AMAN`), menyajikan rekapitulasi kapasitas jam belajar, serta mendukung pengurutan dan pencarian data.

## 2. Rancangan Sistem dan Algoritma
- **Struktur Data (`TugasBelajar`):** menyimpan `id`, `kode_mk`, `judul`, `sks`, `sisa_hari`, `estimasi_jam`, `jam_selesai`, dan `skor_prioritas` dalam array statis berkapasitas `20` data (`MAX_TUGAS = 20`).
- **Skoring Prioritas & Status:** sisa jam dihitung sebagai `max(0, estimasi_jam - jam_selesai)` melalui `hitung_sisa_jam`, dengan skor prioritas `Faktor Deadline + (SKS * 10) + (Sisa Jam * 2)` (`50.0` jika `sisa_hari <= 0`, atau `100.0 / sisa_hari` jika `sisa_hari > 0`), lalu diklasifikasikan ke status prioritas yang sesuai lewat `tentukan_status`.
- **Rekapitulasi Kapasitas Belajar:** merangkum jumlah tugas tercatat, jumlah tugas selesai dan kritis, total estimasi jam, jam selesai beserta persentasenya, total sisa jam, rata-rata sisa hari, perkiraan kebutuhan jam/hari, dan rata-rata skor prioritas.
- **Algoritma Pengurutan & Pencarian:**
  - *Insertion Sort* (`urutkan_berdasarkan_skor`) mengurutkan data dari skor prioritas tertinggi ke terendah.
  - *Linear Search* (`cari_berdasarkan_kode_mk`) menelusuri tugas berdasarkan kode mata kuliah dan menampilkan hasilnya lewat `cetak_detail_tugas`.
  - *Binary Search* (`cari_berdasarkan_id_binary`) mencari data berdasarkan `id` pada salinan array lokal yang diurutkan *Insertion Sort* berdasarkan `id` (`salin_dan_urut_id` / `urutkan_berdasarkan_id`), sehingga urutan daftar utama tetap terjaga.
- **Diagram Alur:** dirancang pada `docs/flowchart-program.drawio` dan diekspor ke `docs/flowchart-program.png` (ditautkan di `docs/rancangan.md`).

## 3. Hasil Pengujian dan Evaluasi
Pengujian dilakukan di terminal menggunakan `gcc src/main.c -o tugas_belajar.exe -Wall -Wextra` dan `.\tugas_belajar.exe` dengan rincian kasus uji tercatat pada `docs/pengujian.md`:
- Alur utama menu `0 - 7` (tambah tugas, tampil daftar, rekap beban belajar, urutkan skor prioritas, cari kode MK, cari ID, reset 5 data contoh, dan keluar) berjalan sesuai keluaran yang diharapkan.
- Validasi angka di luar rentang, teks kosong/spasi saja, ID duplikat, kapasitas penuh (`20`), dan kondisi data kosong (`0`) tertangani tanpa *crash*.
- **Evaluasi & Peningkatan:** saat menambahkan tugas baru, daftar ID yang sudah terpakai ditampilkan sebelum input ID agar pengguna lebih mudah memilih ID baru; ke depannya pengembangan lanjutan dapat diarahkan pada penyimpanan/pemuatan data eksternal persisten bila diperlukan di luar cakupan tugas akhir.

## 4. Refleksi Proses Pengerjaan
Melalui proses perancangan, implementasi di `src/main.c`, pengujian di terminal, serta penyusunan dokumentasi di `docs/` (`usulan-masalah.md`, `rancangan.md`, `penggunaan-ai.md`, `pengujian.md`, `catatan-proses.md`, dan `laporan.md`), pemahaman terhadap manajemen struktur data `struct`, validasi input terminal, dan pemisahan urutan pencarian *Binary Search* dari daftar utama menjadi lebih matang. Seluruh riwayat tahapan dan kendala tercatat pada `docs/catatan-proses.md` dan `docs/penggunaan-ai.md`.