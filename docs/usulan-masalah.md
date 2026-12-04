# Usulan Masalah: Manajemen Beban Belajar Mandiri & Skoring Prioritas Deadline

## 1. Konteks dan Calon Pengguna
- **Konteks:** aktivitas perkuliahan dan belajar mandiri mahasiswa menjelang kuis, praktikum, dan tenggat tugas mata kuliah.
- **Calon pengguna:** mahasiswa yang menangani beberapa mata kuliah dengan bobot SKS, sisa hari menuju *deadline*, serta durasi pengerjaan yang berbeda-beda.

## 2. Masalah dan Cara Saat Ini
- Mahasiswa sering hanya melihat judul tugas atau tanggal *deadline* tanpa memperkirakan berapa jam waktu belajar mandiri yang sebenarnya dibutuhkan, sehingga baru sadar kewalahan saat waktu menipis.
- Ketika beberapa tugas menumpuk, mahasiswa kesulitan menentukan mana yang harus dikerjakan lebih dulu dan berapa sisa jam yang perlu dikejar per hari.
- Selama ini penanganan umumnya dilakukan secara manual lewat catatan acak, ingatan, atau daftar tugas biasa tanpa perhitungan beban jam maupun skor prioritas yang konsisten.

## 3. Bukti Tahap Empathize
- Berdasarkan pengamatan dan obrolan singkat dengan sesama mahasiswa (tanpa mencantumkan identitas pribadi), kendala utama bukan sekadar lupa nama tugas, melainkan salah memperkirakan durasi jam belajar yang dibutuhkan hingga akhirnya menumpuk di H-1 atau H-2 *deadline*. Banyak yang baru mulai mencicil setelah merasa panik karena tidak punya gambaran sisa jam belajar dibanding sisa hari yang tersedia.

## 4. Solusi dan Manfaat
- Membangun program berbasis terminal C untuk mencatat beban belajar mandiri per tugas (`estimasi_jam` dan `jam_selesai`), menghitung `sisa_jam`, serta menyajikan **rekapitulasi kapasitas jam belajar** (total jam, persentase jam selesai, total sisa jam, rata-rata sisa hari, dan kebutuhan jam per hari).
- Menghitung **skor prioritas** berbasis kedekatan *deadline*, bobot SKS, dan sisa jam belajar, lalu mengklasifikasikan status (`KRITIS`, `PRIORITAS TINGGI`, `SEDANG`, `AMAN`, `SELESAI`).
- Membantu mahasiswa menyusun urutan pengerjaan melalui pengurutan dan mencari tugas spesifik dengan cepat.

## 5. Batasan
- Aplikasi berjalan di terminal berbasis C tanpa antarmuka grafis (GUI), jaringan/internet, basis data eksternal, maupun fitur penyimpanan permanen ke file eksternal.
- Data disimpan dalam memori selama sesi program berjalan (`array of struct` dengan kapasitas maksimal `20` data) dan tidak mengatur alarm notifikasi otomatis.

## 6. Rencana Data, Sorting, dan Searching
- **Rencana data:** menggunakan `array of struct` (`TugasBelajar`) dengan kapasitas maksimal `20` data dan menyediakan `5` data contoh simulasi/anonim untuk demonstrasi serta pengujian.
- **Rencana sorting:** mengurutkan data berdasarkan **skor prioritas** (dari tertinggi ke terendah) menggunakan **Insertion Sort** buatan sendiri, serta mengurutkan berdasarkan **ID** untuk mendukung pencarian biner.
- **Rencana searching:** menggunakan **Linear Search** untuk mencari tugas berdasarkan **Kode Mata Kuliah** (bisa menghasilkan lebih dari satu data) dan **Binary Search** untuk mencari tugas berdasarkan **ID** pada data yang sudah terurut ID.