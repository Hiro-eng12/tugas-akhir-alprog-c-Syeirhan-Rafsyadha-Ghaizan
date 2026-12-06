# Pernyataan Penggunaan AI dan Sumber Lain

## 1. Pernyataan Penggunaan AI

Saya menggunakan AI sebagai alat bantu pendukung dalam proses pengerjaan tugas ini. Bantuan yang diperoleh berupa penjelasan konsep, saran penyelesaian kendala, serta masukan dalam penyusunan dan penyelarasan dokumen.

Penggunaan AI hanya dimanfaatkan sebagai referensi tambahan dan tidak menggantikan proses pengerjaan maupun pengambilan keputusan secara mandiri. Kontribusi utama dalam pengerjaan tugas akhir dilakukan secara mandiri, mulai dari memahami permasalahan, menyusun solusi, hingga melakukan kompilasi, pengujian di terminal, dan evaluasi. Setiap keluaran dari AI diperiksa kembali dan disesuaikan dengan kebutuhan serta kondisi pengerjaan yang sebenarnya.

## 2. Sumber Pustaka dan Referensi Belajar Lain

- Sumber belajar looping, kondisi dan fungsi: https://youtu.be/7PVa6TmkHk0?si=unodl_viMwMPMba3
- Sumber belajar struktur: https://youtu.be/M6jr_0NceAU?si=xOZRNZW3QGJv7pTS
- Sumber belajar sorting dan searching: https://youtu.be/eTJsMWIAslk?si=WKpg_qCUWcMemrjl
- Cara penggunaan git dan git hub: https://youtu.be/u0zqtYU-rJA?si=J3gWJ2nuKxwWi-H6
- Cara menghubungkan vs code ke git hub: https://youtu.be/RRxCU73SQSY?si=w8XyiprL9qYP1VrZ

## 3. Interaksi Paling Berpengaruh dengan AI

### Konsultasi Konsep dan Pemahaman Materi
- **Prompt / pertanyaan:** Meminta penjelasan mengenai konsep atau materi yang berkaitan dengan pengerjaan tugas akhir, seperti *array of struct*, *Insertion Sort*, *Linear Search*, *Binary Search*, serta perancangan formula skoring prioritas dan status urgensi.
- **Ringkasan keluaran:** AI memberikan penjelasan dasar, perbandingan pendekatan, dan gambaran alur logika sebagai bahan pemahaman tambahan.
- **Bagian yang diterima / diubah / ditolak:** Penjelasan dasar dan prinsip pemisahan urutan pencarian *Binary Search* dari daftar utama diterima dan disesuaikan dengan kebutuhan program; usulan yang tidak sesuai dengan batasan tugas akhir disaring dan tidak digunakan.
- **Cara memeriksa hasilnya:** Membandingkan penjelasan dengan materi kuliah serta menguji perilakunya secara langsung pada program C.

### Konsultasi Kendala Teknis
- **Prompt / pertanyaan:** Meminta saran terkait kendala teknis dan perapihan kode selama proses pengerjaan, seperti validasi input terminal, pencegahan perubahan urutan daftar saat pencarian ID di `src/main.c`.
- **Ringkasan keluaran:** AI memberikan beberapa kemungkinan penyebab masalah, alternatif struktur fungsi *helper*, serta langkah perbaikan yang dapat dipertimbangkan.
- **Bagian yang diterima / diubah / ditolak:** Saran yang relevan diterima dan disesuaikan dengan kode aktual (`src/main.c`), sedangkan bagian yang kurang cocok dengan alur program yang sudah berjalan diubah atau ditolak.
- **Cara memeriksa hasilnya:** Mengompilasi ulang dengan `gcc src/main.c -o tugas_belajar.exe -Wall -Wextra` dan menjalankan skenario uji di terminal untuk memastikan tidak ada *error*, *warning*, maupun *crash*.

### Perbaikan Penyusunan Dokumen
- **Prompt / pertanyaan:** Meminta masukan untuk memperbaiki susunan kalimat, kejelasan informasi, dan keselarasan istilah antara kode program dan berkas dokumentasi.
- **Ringkasan keluaran:** AI memberikan saran perbaikan struktur bagian, tata bahasa, dan penyesuaian nama fungsi/alur agar konsisten.
- **Bagian yang diterima / diubah / ditolak:** Masukan yang memperjelas alur dan menyelaraskan istilah diterima, saran yang berlebihan atau tidak sesuai kondisi aktual disesuaikan atau ditolak.
- **Cara memeriksa hasilnya:** Membaca ulang seluruh berkas dan mencocokkan nama fungsi, fitur, serta hasil pengujian dengan implementasi akhir.