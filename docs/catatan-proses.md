# Catatan Proses Pengerjaan

## Tahap Perancangan & Struktur Data (Awal)
- **Tanggal / Tahap:** Tahap Perancangan Awal (Menjelang 9 Desember 2026)
- **Hal yang dikerjakan:** Menetapkan fokus program terminal berbahasa C untuk manajemen beban belajar mandiri dan skoring prioritas deadline dengan kapasitas maksimum `20` data (`MAX_TUGAS = 20`), merancang struktur `TugasBelajar`, menyusun `docs/usulan-masalah.md`, serta memulai `docs/rancangan.md` dan *flowchart* alur program di draw.io (`flowchart-program.drawio` dan `flowchart-program.png`).
- **Masalah / kendala yang dihadapi:** Perlu merumuskan formula skoring prioritas yang tetap masuk akal ketika `sisa_hari` bernilai `0` atau kecil, sekaligus memastikan format blok kode dan tautan gambar di `docs/rancangan.md` rapi.
- **Keputusan / langkah selanjutnya:** Menggunakan `50.0` sebagai faktor deadline saat `sisa_hari <= 0` dan `100.0 / sisa_hari` saat `sisa_hari > 0`, melengkapi seluruh bagian `docs/rancangan.md`, dan menautkan `flowchart-program.png`.

## Tahap Implementasi Fitur & Algoritma Pencarian/Pengurutan
- **Tanggal / Tahap:** Tahap Implementasi & Integrasi (`src/main.c`)
- **Hal yang dikerjakan:** Mengembangkan menu utama (`0 - 7`) di `src/main.c` meliputi tambah tugas dengan validasi input, tampilan daftar beban belajar, rekapitulasi kapasitas jam belajar, *Insertion Sort* menurun berdasarkan skor prioritas, *Linear Search* berdasarkan kode mata kuliah, *Binary Search* berdasarkan ID, serta reset 5 data contoh.
- **Masalah / kendala yang dihadapi:** Melakukan *Binary Search* berdasarkan ID secara langsung pada array utama berisiko mengubah urutan daftar yang sebelumnya sudah diurutkan berdasarkan skor prioritas.
- **Keputusan / langkah selanjutnya:** Menyalin data aktif ke array lokal sementara (`salinan`) di dalam fungsi pencarian ID, mengurutkan `salinan` dengan *Insertion Sort* berdasarkan ID, lalu menjalankan *Binary Search* pada salinan tersebut agar urutan daftar utama tetap terjaga.

## Tahap Pengujian Terminal, Penyesuaian Data MK & Evaluasi Progres
- **Tanggal / Tahap:** Sabtu, 5 Desember 2026 — Tahap Pengujian & Penyesuaian Dokumentasi
- **Hal yang dikerjakan:** Mengompilasi program menggunakan `gcc src/main.c -o tugas_belajar.exe -Wall -Wextra`, menguji menu `0 - 7` di terminal PowerShell, mencatat hasilnya ke `docs/pengujian.md`, dan menyelaraskan data contoh dengan mata kuliah asli (`AI200`, `AI201`, `AI202`, `AI204`, `KU100`).
- **Masalah / kendala yang dihadapi:** Seluruh alur utama berjalan lancar sesuai input dan output yang diharapkan, tetapi saat akan menambahkan tugas baru (menu `1`), daftar ID yang sudah terpakai (`101 - 105` pada data contoh) belum langsung terlihat di layar sehingga pengguna perlu mengecek daftar terlebih dahulu agar tidak memasukkan ID yang sudah dipakai.
- **Keputusan / langkah selanjutnya:** Mempertahankan hasil pengujian saat ini sebagai acuan validasi fungsi yang ada, menambahkan tampilan daftar ID terpakai saat tambah data, serta merapikan kode dan menyelaraskan seluruh dokumentasi sebelum batas akhir 9 Desember 2026, pukul 23:59 WIB.

## Perapihan Kode, Fitur ID Terpakai & Sinkronisasi Dokumentasi
- **Tanggal / Tahap:** Minggu, 6 Desember 2026 — Tahap Refaktorisasi & Finalisasi Dokumen
- **Hal yang dikerjakan:** Menambahkan tampilan daftar ID terpakai (`tampilkan_id_terpakai`) sebelum input ID pada menu tambah tugas, merapikan dan meringkas `src/main.c` dengan fungsi *helper* agar lebih mudah dibaca tanpa mengurangi fitur apa pun, menghapus berkas `data/contoh-data.txt` yang tidak digunakan, serta menyelaraskan `README.md`, `docs/pengujian.md`, `docs/rancangan.md`, `docs/laporan.md`, dan `docs/usulan-masalah.md`.
- **Masalah / kendala yang dihadapi:** Kode di `src/main.c` memiliki beberapa logika berulang (seperti pembatasan sisa jam, kapitalisasi string, penyalinan array untuk *sorting* ID, dan pencetakan detail hasil pencarian) sehingga panjang kode terasa kurang ringkas untuk dipelajari kembali.
- **Keputusan / langkah selanjutnya:** Mengecek berkas dokumentasi terakhir (`docs/penggunaan-ai.md`), melakukan kompilasi dan pengujian akhir di terminal.